#include "save_reader.h"

#include "ability_factory.h"
#include "attack_booster.h"
#include "constants.h"
#include "energy_drink.h"
#include "healing_potion.h"
#include "level_generator.h"

void SaveReader::ApplyHealthAndEnergy(Robot& robot, int hp, int en) const {
  robot.TakeDamage(robot.max_health() - hp);
  robot.ConsumeEnergy(robot.max_energy() - en);
}

bool SaveReader::ReadRobotExtras(std::ifstream& in, Robot& robot) const {
  int count = 0;
  if (!(in >> count) || count < 0 || count > config::kMaxAbilitiesCount) {
    return false;
  }
  AbilityFactory factory;
  for (int i = 0; i < count; ++i) {
    int id = 0, lvl = 0;
    if (!(in >> id >> lvl) || id < 0 || id >= config::kMaxAbilitiesCount ||
        lvl < 1) {
      return false;
    }
    auto ab = factory.Create(static_cast<AbilityType>(id));
    for (int u = 1; u < lvl; ++u) ab->Upgrade();
    robot.ability_manager().AddAbility(std::move(ab));
  }
  if (!(in >> count) || count < 0) return false;
  LevelGenerator gen;
  for (int i = 0; i < count; ++i) {
    int id = 0;
    if (!(in >> id)) return false;
    robot.AddStatus(gen.CreateRandomStatus());
  }
  return true;
}

bool SaveReader::ReadPlayer(std::ifstream& in, PlayerRobot& player) const {
  std::string tag;
  int x = 0, y = 0, rank = 1, hp = 0, en = 0, items = 0;
  if (!(in >> tag >> x >> y >> rank >> hp >> en) ||
      tag != config::kSaveTagPlayer || hp <= 0 || rank < 1) {
    return false;
  }
  int exp = config::kInitialMaxRankExperience;
  for (int r = 1; r < rank; ++r) {
    player.GainExperience(exp);
    exp += config::kExperienceUp;
  }
  player.SetPosition(x, y);
  ApplyHealthAndEnergy(player, hp, en);
  if (!ReadRobotExtras(in, player) || !(in >> items) || items < 0) {
    return false;
  }
  for (int i = 0; i < items; ++i) {
    int id = 0;
    if (!(in >> id) || id < 0 || id >= config::kItemTypesCount) return false;
    if (id == 0) {
      player.inventory()->AddItem(
          std::make_unique<HealingPotion>(config::kHealingPotionAmount));
    } else if (id == 1) {
      player.inventory()->AddItem(
          std::make_unique<EnergyDrink>(config::kEnergyDrinkAmount));
    } else {
      player.inventory()->AddItem(std::make_unique<AttackBooster>(
          config::kAttackBoostAmount, config::kAttackBoostTurns));
    }
  }
  return true;
}

bool SaveReader::ReadField(std::ifstream& in, Field& field) const {
  LevelGenerator gen;
  for (int y = 0; y < field.height(); ++y) {
    for (int x = 0; x < field.width(); ++x) {
      int acc = 0, count = 0;
      if (!(in >> acc >> count) || count < 0 ||
          count > config::kMaxCellStatusesCount) {
        return false;
      }
      Cell& cell = field.GetCellModifiable(x, y);
      cell.set_accessible(acc == 1);
      for (int i = 0; i < count; ++i) {
        int id = 0;
        if (!(in >> id)) return false;
        cell.AddStatus(gen.CreateRandomStatus());
      }
    }
  }
  return true;
}

bool SaveReader::ReadBots(std::ifstream& in, const Field& field,
                          UnitManager& units) const {
  std::string tag;
  int count = 0;
  if (!(in >> tag >> count) || tag != config::kSaveTagBots || count < 0) {
    return false;
  }
  for (int i = 0; i < count; ++i) {
    int enemy = 0, x = 0, y = 0, max_hp = 0, hp = 0, dmg = 0, max_en = 0,
        en = 0;
    if (!(in >> enemy >> x >> y >> max_hp >> hp >> dmg >> max_en >> en) ||
        max_hp <= 0 || hp <= 0 || !field.IsAccessible(x, y)) {
      return false;
    }
    Robot bot(max_hp, dmg, max_en, enemy == 1);
    bot.SetPosition(x, y);
    ApplyHealthAndEnergy(bot, hp, en);
    if (!ReadRobotExtras(in, bot)) return false;
    units.AddBot(std::move(bot));
  }
  return true;
}

bool SaveReader::PeekStrategyId(const std::string& filename,
                                int& out_strategy_id) const {
  std::ifstream in(filename);
  std::string tag;
  int id = 0;
  if (!in.is_open() || !(in >> tag >> id) || tag != config::kSaveTagMeta) {
    return false;
  }
  out_strategy_id = id;
  return true;
}

bool SaveReader::Load(const std::string& filename, int expected_strategy_id,
                      int& level_num, DifficultyManager& difficulty,
                      Field& field, UnitManager& units) const {
  std::ifstream in(filename);
  std::string meta_tag, field_tag;
  int strategy_id = 0, tmp_level = 0, diff_lvl = 0, mod_id = 0, w = 0, h = 0;
  if (!in.is_open() ||
      !(in >> meta_tag >> strategy_id >> tmp_level >> diff_lvl >> mod_id) ||
      meta_tag != config::kSaveTagMeta || strategy_id != expected_strategy_id ||
      tmp_level < 1) {
    return false;
  }
  UnitManager tmp_units;
  if (!ReadPlayer(in, tmp_units.player()) || !(in >> field_tag >> w >> h) ||
      field_tag != config::kSaveTagField) {
    return false;
  }
  Field tmp_field(h, w);
  if (tmp_field.width() != w || tmp_field.height() != h ||
      !ReadField(in, tmp_field) || !ReadBots(in, tmp_field, tmp_units) ||
      !tmp_field.IsAccessible(tmp_units.player().x(), tmp_units.player().y())) {
    return false;
  }
  level_num = tmp_level;
  difficulty.SetState(diff_lvl, static_cast<GameModifier>(mod_id));
  field = std::move(tmp_field);
  units = std::move(tmp_units);
  return true;
}
