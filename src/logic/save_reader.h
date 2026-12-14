#ifndef SAVE_READER_H_
#define SAVE_READER_H_

#include <fstream>
#include <string>

#include "difficulty_manager.h"
#include "field.h"
#include "unit_manager.h"

class SaveReader {
 private:
  void ApplyHealthAndEnergy(Robot& robot, int hp, int en) const;
  bool ReadRobotExtras(std::ifstream& in, Robot& robot) const;
  bool ReadPlayer(std::ifstream& in, PlayerRobot& player) const;
  bool ReadField(std::ifstream& in, Field& field) const;
  bool ReadBots(std::ifstream& in, const Field& field,
                UnitManager& units) const;

 public:
  bool PeekStrategyId(const std::string& filename, int& out_strategy_id) const;
  bool Load(const std::string& filename, int expected_strategy_id,
            int& level_num, DifficultyManager& difficulty, Field& field,
            UnitManager& units) const;
};

#endif
