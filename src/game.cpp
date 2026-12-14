#include "game.h"

#include <cstdlib>
#include <ctime>

#include "level_generator.h"

template <typename LevelStrategy>
Game<LevelStrategy>::Game(int height, int width, int diff, GameView* view,
                          Logger* logger)
    : field_(height, width),
      view_(view),
      logger_(logger),
      level_(1),
      to_menu_(false) {
  std::srand(static_cast<unsigned int>(std::time(nullptr)));
  difficulty_.SetDifficulty(diff);
  turn_.set_view(view_);
  turn_.set_logger(logger_);
}

template <typename LevelStrategy>
void Game<LevelStrategy>::GrantReward(bool is_initial) {
  if (view_ == nullptr) return;
  int choice = view_->ChooseReward(units_, is_initial);
  AbilityType type = static_cast<AbilityType>(choice - 1);
  if (!is_initial && !difficulty_.CanUpgradeAbilities() &&
      units_.player().ability_manager().HasAbility(type)) {
    return;
  }
  factory_.ApplyReward(units_.player(), choice);
}

template <typename LevelStrategy>
bool Game<LevelStrategy>::LoadState() {
  return storage_.Load(strategy_.StrategyId(), level_, difficulty_, field_,
                       units_, nullptr, logger_);
}

template <typename LevelStrategy>
void Game<LevelStrategy>::Run(const InputManager& input, bool skip_init) {
  units_.player().set_on_rank_up([this](PlayerRobot&) { GrantReward(false); });
  if (!skip_init) {
    if (!strategy_.LoadLevel(level_, difficulty_.StatMultiplier(), field_,
                             units_)) {
      return;
    }
    GrantReward(true);
  }
  while (units_.player().current_health() > 0 && !to_menu_) {
    if (units_.CheckVictoryCondition() &&
        !storage_.AdvanceLevel(strategy_, level_, difficulty_, field_, units_,
                               logger_)) {
      break;
    }
    if (view_) view_->Render(field_, units_);
    Command cmd = input.GetCommand();
    if (cmd == Command::kQuit) return;
    if (cmd == Command::kMainMenu) {
      to_menu_ = true;
      return;
    }
    ProcessCommand(cmd);
  }
  if (to_menu_ || view_ == nullptr) return;
  view_->Render(field_, units_);
  view_->ShowGameOver(units_.CheckVictoryCondition());
}

template <typename LevelStrategy>
void Game<LevelStrategy>::ProcessCommand(Command cmd) {
  switch (cmd) {
    case Command::kToggleRenderMode:
      if (view_) view_->ToggleMode();
      break;
    case Command::kUseAbility:
      turn_.UsePlayerAbility(field_, units_, difficulty_);
      break;
    case Command::kUseItem:
      turn_.UsePlayerItem(units_);
      break;
    case Command::kSaveGame:
      storage_.Save(strategy_.StrategyId(), level_, difficulty_, field_, units_,
                    view_, logger_);
      break;
    case Command::kLoadGame:
      storage_.Load(strategy_.StrategyId(), level_, difficulty_, field_, units_,
                    view_, logger_);
      break;
    case Command::kMoveUp:
      MakeMove(0, -1);
      break;
    case Command::kMoveDown:
      MakeMove(0, 1);
      break;
    case Command::kMoveLeft:
      MakeMove(-1, 0);
      break;
    case Command::kMoveRight:
      MakeMove(1, 0);
      break;
    case Command::kWait:
      MakeMove(0, 0);
      break;
    default:
      break;
  }
}

template <typename LevelStrategy>
void Game<LevelStrategy>::MakeMove(int dx, int dy) {
  PlayerRobot& p = units_.player();
  if (p.current_health() <= 0 || units_.CheckVictoryCondition()) return;
  turn_.ResetTurn();
  if (difficulty_.ShouldApplyRandomStatus()) {
    LevelGenerator gen;
    p.AddStatus(gen.CreateRandomStatus());
  }
  p.status_manager().ProcessTurnStart(p);
  if (p.current_health() <= 0) return;
  turn_.MovePlayer(field_, units_, dx, dy);
  units_.CleanDeadRobots();
  if (!units_.CheckVictoryCondition()) {
    bots_.ProcessBotTurns(field_, units_, turn_);
    units_.CleanDeadRobots();
  }
  p.status_manager().ProcessTurnEnd(p);
  units_.RestoreEnergyAll();
}

template class Game<FixedLevelStrategy>;
template class Game<RandomLevelStrategy<config::kRandomLevelsCount>>;
template class Game<EndlessLevelStrategy>;
