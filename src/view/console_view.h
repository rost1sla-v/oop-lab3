#ifndef CONSOLE_VIEW_H_
#define CONSOLE_VIEW_H_

#include "action_menu.h"
#include "game_view.h"
#include "input_manager.h"
#include "visual.h"

template <typename Style>
class ConsoleView : public GameView {
 private:
  Visual<Style> visual_;
  ActionMenu menu_;
  const InputManager& input_;

 public:
  explicit ConsoleView(const InputManager& input) : input_(input) {}
  Style& style() { return visual_.style(); }

  void Render(const Field& field, const UnitManager& units);
  void ShowGameOver(bool is_victory);
  void ToggleMode();
  void ShowMessage(const std::string& msg);
  int ChooseReward(const UnitManager& units, bool is_initial);
  int ChooseAbility(const UnitManager& units);
  int ChooseItem(const UnitManager& units);
  bool SelectDistant(const Field& field, const UnitManager& units,
                     const std::vector<Robot*>& targets, int& x, int& y);
  bool SelectTeleport(const Field& field, const UnitManager& units, int range,
                      int& x, int& y);
};

#endif
