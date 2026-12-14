#ifndef LEVEL_GENERATOR_H_
#define LEVEL_GENERATOR_H_

#include <memory>

#include "field.h"
#include "item.h"
#include "status.h"
#include "unit_manager.h"

class LevelGenerator {
 private:
  void SetupObstacles(Field& field, int player_x, int player_y) const;
  void SetupCellStatuses(Field& field, int player_x, int player_y,
                         int level_num) const;
  void AddStatusesToCell(Cell& cell, int level_num) const;
  std::unique_ptr<Item> CreateRandomItem() const;
  void SpawnBots(Field& field, UnitManager& units, int count, bool is_enemy,
                 int level_num, double stat_multiplier) const;

 public:
  void AssignBotAbility(Robot& bot) const;
  std::unique_ptr<Status> CreateRandomStatus() const;
  void Generate(Field& field, UnitManager& units, int level_num = 1,
                double stat_multiplier = 1.0) const;
};

#endif
