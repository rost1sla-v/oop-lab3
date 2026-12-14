#include "console_view.h"

#include <iostream>

template <typename Style>
void ConsoleView<Style>::Render(const Field& field, const UnitManager& units) {
  visual_.Render(field, units);
}

template <typename Style>
void ConsoleView<Style>::ShowGameOver(bool is_victory) {
  visual_.ShowGameOver(is_victory);
}

template <typename Style>
void ConsoleView<Style>::ToggleMode() {
  visual_.ToggleMode();
}

template <typename Style>
void ConsoleView<Style>::ShowMessage(const std::string& msg) {
  std::cout << "\n[INFO] " << msg << "\n";
}

template <typename Style>
int ConsoleView<Style>::ChooseReward(const UnitManager& units,
                                     bool is_initial) {
  return menu_.ChooseAbilityReward(units, input_, is_initial);
}

template <typename Style>
int ConsoleView<Style>::ChooseAbility(const UnitManager& units) {
  return menu_.ChooseAbilityToUse(units, input_);
}

template <typename Style>
int ConsoleView<Style>::ChooseItem(const UnitManager& units) {
  return menu_.ChooseItemToUse(units, input_);
}

template <typename Style>
bool ConsoleView<Style>::SelectDistant(const Field& field,
                                       const UnitManager& units,
                                       const std::vector<Robot*>& targets,
                                       int& x, int& y) {
  return menu_.SelectDistantTarget(visual_, field, units, input_, targets, x,
                                   y);
}

template <typename Style>
bool ConsoleView<Style>::SelectTeleport(const Field& field,
                                        const UnitManager& units, int range,
                                        int& x, int& y) {
  return menu_.SelectTeleportTarget(visual_, field, units, input_, range, x, y);
}

template class ConsoleView<RenderStyle>;
template class ConsoleView<FileRenderStyle>;
