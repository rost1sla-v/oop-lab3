#ifndef VISUAL_H_
#define VISUAL_H_

#include <string>

#include "constants.h"
#include "field.h"
#include "file_render_style.h"
#include "render_mode.h"
#include "render_style.h"
#include "unit_manager.h"

template <typename Style>
class Visual {
 private:
  Style style_;
  RenderMode mode_;
  int highlight_x_;
  int highlight_y_;
  int cursor_x_;
  int cursor_y_;
  int teleport_range_;

  std::string Wrap(const std::string& color, const std::string& sym) const;
  std::string GetRobotText(const UnitManager& units, const Robot* robot, int x,
                           int y) const;
  std::string GetCellText(const Field& field, const UnitManager& units, int x,
                          int y) const;
  std::string GetStatusName(StatusType type) const;
  std::string GetModeName() const;
  void PrintStats(const PlayerRobot& player) const;

 public:
  Visual();
  Style& style() { return style_; }
  void ToggleMode();
  void SetHighlight(int x, int y);
  void SetTeleportOverlay(int range, int cursor_x, int cursor_y);
  void ClearOverlays();
  void Render(const Field& field, const UnitManager& units) const;
  void ShowGameOver(bool is_victory) const;
};

#endif
