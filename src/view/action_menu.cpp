#include "action_menu.h"

#include <iostream>

#include "constants.h"

std::string ActionMenu::GetAbilityName(AbilityType type) const {
  switch (type) {
    case AbilityType::kSquareStrike:
      return "Square Strike";
    case AbilityType::kDistantStrike:
      return "Distant Strike";
    case AbilityType::kHeal:
      return "Heal";
    default:
      return "Teleport";
  }
}

std::string ActionMenu::GetItemName(ItemType type) const {
  switch (type) {
    case ItemType::kHealingPotion:
      return "Healing Potion";
    case ItemType::kEnergyDrink:
      return "Energy Drink";
    default:
      return "Attack Booster";
  }
}

int ActionMenu::ChooseAbilityReward(const UnitManager& units,
                                    const InputManager& input,
                                    bool is_initial) const {
  const AbilityManager& mgr = units.player().ability_manager();
  AbilityType types[config::kMaxAbilitiesCount] = {
      AbilityType::kSquareStrike, AbilityType::kDistantStrike,
      AbilityType::kHeal, AbilityType::kTeleport};

  std::cout << (is_initial ? "\n=== CHOOSE STARTING ABILITY ===\n"
                           : "\n=== RANK UP! CHOOSE ABILITY ===\n");
  for (int i = 0; i < config::kMaxAbilitiesCount; ++i) {
    int lvl = 0;
    for (const auto& ab : mgr.abilities()) {
      if (ab->type() == types[i]) lvl = ab->level();
    }
    std::cout << (i + 1) << ". " << GetAbilityName(types[i]) << " (" << lvl
              << ")\n";
  }
  std::cout << "Choice: ";
  return input.ReadChoice(1, config::kMaxAbilitiesCount);
}

int ActionMenu::ChooseAbilityToUse(const UnitManager& units,
                                   const InputManager& input) const {
  const AbilityManager& mgr = units.player().ability_manager();
  std::cout << "\n=== ABILITIES ===\n";
  for (int i = 0; i < mgr.size(); ++i) {
    std::cout << (i + 1) << ". " << GetAbilityName(mgr.abilities()[i]->type())
              << " (" << mgr.abilities()[i]->level() << ")\n";
  }
  std::cout << "Ability number (or Q): ";
  return input.ReadChoice(1, mgr.size());
}

int ActionMenu::ChooseItemToUse(const UnitManager& units,
                                const InputManager& input) const {
  const Inventory* inv = units.player().inventory();
  std::cout << "\n=== INVENTORY ===\n";
  for (int i = 0; i < inv->size(); ++i) {
    std::cout << (i + 1) << ". " << GetItemName(inv->items()[i]->type())
              << "\n";
  }
  std::cout << "Item number (or Q): ";
  return input.ReadChoice(1, inv->size());
}

template <typename Style>
bool ActionMenu::SelectDistantTarget(Visual<Style>& visual, const Field& field,
                                     const UnitManager& units,
                                     const InputManager& input,
                                     const std::vector<Robot*>& targets,
                                     int& out_x, int& out_y) const {
  int sel = 0;
  while (true) {
    visual.SetHighlight(targets[sel]->x(), targets[sel]->y());
    visual.Render(field, units);
    std::cout << "\nTarget " << (sel + 1) << "/" << targets.size()
              << " | Number, E confirm, Q cancel: ";
    char key = input.ReadActionKey();
    if (key == 'q') {
      visual.ClearOverlays();
      return false;
    }
    if (key == 'e') {
      out_x = targets[sel]->x();
      out_y = targets[sel]->y();
      visual.ClearOverlays();
      return true;
    }
    int idx = key - '1';
    if (idx >= 0 && idx < static_cast<int>(targets.size())) sel = idx;
  }
}

template <typename Style>
bool ActionMenu::SelectTeleportTarget(Visual<Style>& visual, const Field& field,
                                      const UnitManager& units,
                                      const InputManager& input, int range,
                                      int& out_x, int& out_y) const {
  int ox = units.player().x(), oy = units.player().y();
  int cx = ox, cy = oy;
  while (true) {
    visual.SetTeleportOverlay(range, cx, cy);
    visual.Render(field, units);
    std::cout << "\nTeleport (" << cx << "," << cy
              << ") | W/A/S/D, E confirm, Q cancel: ";
    char key = input.ReadActionKey();
    if (key == 'q') {
      visual.ClearOverlays();
      return false;
    }
    if (key == 'e') {
      out_x = cx;
      out_y = cy;
      visual.ClearOverlays();
      return true;
    }
    int nx = cx + (key == 'd') - (key == 'a');
    int ny = cy + (key == 's') - (key == 'w');
    bool inside =
        nx >= 0 && nx < field.width() && ny >= 0 && ny < field.height();
    if (inside && field.GetDistance(ox, oy, nx, ny) <= range) {
      cx = nx;
      cy = ny;
    }
  }
}

template bool ActionMenu::SelectDistantTarget<RenderStyle>(
    Visual<RenderStyle>&, const Field&, const UnitManager&, const InputManager&,
    const std::vector<Robot*>&, int&, int&) const;
template bool ActionMenu::SelectDistantTarget<FileRenderStyle>(
    Visual<FileRenderStyle>&, const Field&, const UnitManager&,
    const InputManager&, const std::vector<Robot*>&, int&, int&) const;
template bool ActionMenu::SelectTeleportTarget<RenderStyle>(
    Visual<RenderStyle>&, const Field&, const UnitManager&, const InputManager&,
    int, int&, int&) const;
template bool ActionMenu::SelectTeleportTarget<FileRenderStyle>(
    Visual<FileRenderStyle>&, const Field&, const UnitManager&,
    const InputManager&, int, int&, int&) const;
