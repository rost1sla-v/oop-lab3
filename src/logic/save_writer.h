#ifndef SAVE_WRITER_H_
#define SAVE_WRITER_H_

#include <fstream>
#include <string>

#include "difficulty_manager.h"
#include "field.h"
#include "unit_manager.h"

class SaveWriter {
 private:
  void WriteRobot(std::ofstream& out, const Robot& robot) const;
  void WriteMeta(std::ofstream& out, int strategy_id, int level_num,
                 const DifficultyManager& difficulty) const;
  void WritePlayer(std::ofstream& out, const PlayerRobot& player) const;
  void WriteField(std::ofstream& out, const Field& field) const;
  void WriteBots(std::ofstream& out, const UnitManager& units) const;

 public:
  bool Save(const std::string& filename, int strategy_id, int level_num,
            const DifficultyManager& difficulty, const Field& field,
            const UnitManager& units) const;
};

#endif
