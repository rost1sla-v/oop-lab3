#include "turn_controller.h"

#include "constants.h"

void TurnController::Log(LogLevel lvl, const std::string& msg) const {
  if (logger_ != nullptr) logger_->Log(lvl, msg);
}

void TurnController::HandleCollision(UnitManager& units, Robot& initiator,
                                     int x, int y) const {
  Robot* target = units.GetRobot(x, y);
  if (target == nullptr) return;
  initiator.Interact(*target);
  Log(LogLevel::kInfoGame, "Combat interaction");
  if (target->is_dead() && &initiator == &units.player()) {
    units.player().GainExperience(config::kInteractExperienceAmount);
  }
}

void TurnController::TryStepRobot(Field& field, UnitManager& units,
                                  Robot& robot, int x, int y) const {
  if (!field.IsAccessible(x, y)) {
    if (&robot == &units.player()) Log(LogLevel::kErrorGame, "Blocked move");
    return;
  }
  if (units.GetRobot(x, y) != nullptr) {
    HandleCollision(units, robot, x, y);
    return;
  }
  robot.SetPosition(x, y);
  field.GetCellModifiable(x, y).ApplyStatuses(robot);
  if (&robot == &units.player()) Log(LogLevel::kInfoGame, "Player moved");
}

void TurnController::MovePlayer(Field& field, UnitManager& units, int dx,
                                int dy) const {
  if (dx == 0 && dy == 0) {
    Log(LogLevel::kInfoGame, "Player passed turn");
    return;
  }
  PlayerRobot& player = units.player();
  if (!player.status_manager().CanMove()) {
    Log(LogLevel::kErrorGame, "Player slowed");
    return;
  }
  TryStepRobot(field, units, player, player.x() + dx, player.y() + dy);
}

bool TurnController::SelectTarget(Field& field, UnitManager& units, Ability& ab,
                                  int& tx, int& ty) const {
  if (view_ == nullptr) return false;
  if (ab.type() == AbilityType::kTeleport) {
    return view_->SelectTeleport(field, units, ab.range(), tx, ty);
  }
  PlayerRobot& p = units.player();
  std::vector<Robot*> targets;
  for (Robot& bot : units.bots()) {
    if (!bot.is_dead() &&
        field.GetDistance(p.x(), p.y(), bot.x(), bot.y()) <= ab.range()) {
      targets.push_back(&bot);
    }
  }
  if (targets.empty()) {
    Log(LogLevel::kErrorGame, "No targets in range");
    return false;
  }
  return view_->SelectDistant(field, units, targets, tx, ty);
}

void TurnController::AwardKills(UnitManager& units) const {
  int killed = 0;
  for (const Robot& bot : units.bots()) {
    if (bot.is_dead()) ++killed;
  }
  units.CleanDeadRobots();
  for (int i = 0; i < killed; ++i) {
    units.player().GainExperience(config::kInteractExperienceAmount);
  }
}

void TurnController::UsePlayerAbility(Field& field, UnitManager& units,
                                      const DifficultyManager& diff) {
  if (view_ == nullptr || !diff.CanUseMoreAbilities(abilities_used_)) {
    Log(LogLevel::kErrorGame, "Cannot use ability");
    return;
  }
  PlayerRobot& p = units.player();
  AbilityManager& mgr = p.ability_manager();
  int idx = view_->ChooseAbility(units) - 1;
  if (idx < 0 || idx >= mgr.size()) return;

  Ability& ab = *mgr.abilities()[idx];
  int tx = p.x(), ty = p.y();
  if (ab.NeedsTarget() && !SelectTarget(field, units, ab, tx, ty)) return;
  if (!mgr.UseAbility(idx, p, field, units, tx, ty)) {
    Log(LogLevel::kErrorGame, "Ability failed");
    return;
  }
  ++abilities_used_;
  Log(LogLevel::kInfoGame, "Ability used");
  if (ab.type() == AbilityType::kTeleport) {
    field.GetCellModifiable(p.x(), p.y()).ApplyStatuses(p);
  }
  AwardKills(units);
}

void TurnController::UsePlayerItem(UnitManager& units) const {
  if (view_ == nullptr) return;
  PlayerRobot& p = units.player();
  Inventory* inv = p.inventory();
  if (inv == nullptr || inv->empty()) return;
  int idx = view_->ChooseItem(units) - 1;
  if (idx >= 0 && idx < inv->size()) {
    inv->UseItem(idx, p);
    Log(LogLevel::kInfoGame, "Item used");
  }
}
