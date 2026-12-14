#ifndef GAME_VIEW_H_
#define GAME_VIEW_H_

#include <string>
#include <vector>

#include "field.h"
#include "unit_manager.h"

class GameView {
 public:
  virtual ~GameView() = default;
  virtual void Render(const Field& field, const UnitManager& units) = 0;
  virtual void ShowGameOver(bool is_victory) = 0;
  virtual void ToggleMode() = 0;
  virtual void ShowMessage(const std::string& msg) = 0;
  virtual int ChooseReward(const UnitManager& units, bool is_initial) = 0;
  virtual int ChooseAbility(const UnitManager& units) = 0;
  virtual int ChooseItem(const UnitManager& units) = 0;
  virtual bool SelectDistant(const Field& field, const UnitManager& units,
                             const std::vector<Robot*>& targets, int& x,
                             int& y) = 0;
  virtual bool SelectTeleport(const Field& field, const UnitManager& units,
                              int range, int& x, int& y) = 0;
};

#endif
