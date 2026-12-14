#ifndef LEVEL_STRATEGY_H_
#define LEVEL_STRATEGY_H_

#include "field.h"
#include "unit_manager.h"

class LevelStrategy {
 public:
  virtual ~LevelStrategy() = default;
  virtual int StrategyId() const = 0;
  virtual bool HasNextLevel(int current_level) const = 0;
  virtual bool LoadLevel(int level_num, double stat_multiplier, Field& field,
                         UnitManager& units) const = 0;
};

#endif
