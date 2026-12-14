#include "fixed_level_strategy.h"

#include <fstream>

std::string FixedLevelStrategy::GetLevelFilename(int level_num) const {
  return std::string(config::kLevelFilePrefix) + std::to_string(level_num) +
         config::kLevelFileExt;
}

bool FixedLevelStrategy::HasNextLevel(int current_level) const {
  std::ifstream file(GetLevelFilename(current_level + 1));
  return file.is_open();
}

bool FixedLevelStrategy::ParseCellChar(char ch, int x, int y,
                                       double stat_multiplier, Field& field,
                                       UnitManager& units) const {
  switch (ch) {
    case '.':
      return true;
    case '#':
      field.GetCellModifiable(x, y).set_accessible(false);
      return true;
    case 'P':
      units.player().SetPosition(x, y);
      return true;
    case 'S':
      field.GetCellModifiable(x, y).AddStatus(helper_.CreateRandomStatus());
      return true;
    case 'E': {
      int hp = static_cast<int>(config::kInitialBotHealth * stat_multiplier);
      int dmg =
          static_cast<int>(config::kInitialBotAttackDamage * stat_multiplier);
      Robot enemy(hp, dmg, config::kInitialBotEnergy, true);
      enemy.SetPosition(x, y);
      helper_.AssignBotAbility(enemy);
      units.AddBot(std::move(enemy));
      return true;
    }
    case 'A': {
      Robot ally(config::kInitialBotHealth, config::kInitialBotAttackDamage,
                 config::kInitialBotEnergy, false);
      ally.SetPosition(x, y);
      units.AddBot(std::move(ally));
      return true;
    }
    default:
      return false;
  }
}

bool FixedLevelStrategy::LoadLevel(int level_num, double stat_multiplier,
                                   Field& field, UnitManager& units) const {
  std::ifstream file(GetLevelFilename(level_num));
  int width = 0;
  int height = 0;
  if (!file.is_open() || !(file >> width >> height)) {
    return false;
  }

  Field loaded_field(height, width);
  if (loaded_field.width() != width || loaded_field.height() != height) {
    return false;
  }

  units.ClearBots();
  for (int y = 0; y < height; ++y) {
    std::string row;
    if (!(file >> row) || static_cast<int>(row.size()) != width) {
      return false;
    }
    for (int x = 0; x < width; ++x) {
      if (!ParseCellChar(row[x], x, y, stat_multiplier, loaded_field, units)) {
        return false;
      }
    }
  }

  field = std::move(loaded_field);
  return true;
}
