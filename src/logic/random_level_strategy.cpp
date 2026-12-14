#include "random_level_strategy.h"

#include "constants.h"

template <int TotalLevels>
bool RandomLevelStrategy<TotalLevels>::HasNextLevel(int current_level) const {
  return current_level < TotalLevels;
}

template <int TotalLevels>
bool RandomLevelStrategy<TotalLevels>::LoadLevel(int level_num,
                                                 double stat_multiplier,
                                                 Field& field,
                                                 UnitManager& units) const {
  if (level_num < 1 || level_num > TotalLevels) {
    return false;
  }
  generator_.Generate(field, units, level_num, stat_multiplier);
  return true;
}

template class RandomLevelStrategy<config::kRandomLevelsCount>;
