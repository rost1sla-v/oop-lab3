#ifndef ACTION_MENU_H_
#define ACTION_MENU_H_

#include <string>
#include <vector>

#include "field.h"
#include "input_manager.h"
#include "unit_manager.h"
#include "visual.h"

class ActionMenu {
 private:
  std::string GetAbilityName(AbilityType type) const;
  std::string GetItemName(ItemType type) const;

 public:
  int ChooseAbilityReward(const UnitManager& units, const InputManager& input,
                          bool is_initial) const;
  int ChooseAbilityToUse(const UnitManager& units,
                         const InputManager& input) const;
  int ChooseItemToUse(const UnitManager& units,
                      const InputManager& input) const;
  template <typename Style>
  bool SelectDistantTarget(Visual<Style>& visual, const Field& field,
                           const UnitManager& units, const InputManager& input,
                           const std::vector<Robot*>& targets, int& out_x,
                           int& out_y) const;
  template <typename Style>
  bool SelectTeleportTarget(Visual<Style>& visual, const Field& field,
                            const UnitManager& units, const InputManager& input,
                            int range, int& out_x, int& out_y) const;
};

#endif
