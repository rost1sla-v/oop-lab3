#include "endless_level_strategy.h"

bool EndlessLevelStrategy::HasNextLevel(int current_level) const {
  return current_level >= 1;
}

bool EndlessLevelStrategy::LoadLevel(int level_num, double stat_multiplier,
                                     Field& field, UnitManager& units) const {
  generator_.Generate(field, units, level_num, stat_multiplier);
  return true;
}
