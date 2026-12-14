#ifndef SESSION_STORAGE_H_
#define SESSION_STORAGE_H_

#include "difficulty_manager.h"
#include "field.h"
#include "game_view.h"
#include "level_strategy.h"
#include "logger.h"
#include "unit_manager.h"

class SessionStorage {
 public:
  void Save(int strategy_id, int level, const DifficultyManager& diff,
            const Field& field, const UnitManager& units, GameView* view,
            Logger* logger) const;
  bool Load(int strategy_id, int& level, DifficultyManager& diff, Field& field,
            UnitManager& units, GameView* view, Logger* logger) const;
  bool AdvanceLevel(const LevelStrategy& strategy, int& level,
                    DifficultyManager& diff, Field& field, UnitManager& units,
                    Logger* logger) const;
};

#endif
