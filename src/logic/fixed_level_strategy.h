#ifndef FIXED_LEVEL_STRATEGY_H_
#define FIXED_LEVEL_STRATEGY_H_

#include <string>

#include "constants.h"
#include "level_generator.h"
#include "level_strategy.h"

class FixedLevelStrategy : public LevelStrategy {
 private:
  LevelGenerator helper_;
  std::string GetLevelFilename(int level_num) const;
  bool ParseCellChar(char ch, int x, int y, double stat_multiplier,
                     Field& field, UnitManager& units) const;

 public:
  int StrategyId() const { return config::kFixedStrategyId; }
  bool HasNextLevel(int current_level) const;
  bool LoadLevel(int level_num, double stat_multiplier, Field& field,
                 UnitManager& units) const;
};

#endif
