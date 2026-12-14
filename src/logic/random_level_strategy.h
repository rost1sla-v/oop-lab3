#ifndef RANDOM_LEVEL_STRATEGY_H_
#define RANDOM_LEVEL_STRATEGY_H_

#include "constants.h"
#include "level_generator.h"
#include "level_strategy.h"

template <int TotalLevels>
class RandomLevelStrategy : public LevelStrategy {
 private:
  LevelGenerator generator_;

 public:
  int StrategyId() const { return config::kRandomStrategyId; }
  bool HasNextLevel(int current_level) const;
  bool LoadLevel(int level_num, double stat_multiplier, Field& field,
                 UnitManager& units) const;
};

#endif
