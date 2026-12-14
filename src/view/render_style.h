#ifndef RENDER_STYLE_H_
#define RENDER_STYLE_H_

#include <map>
#include <string>

#include "render_mode.h"
#include "status_type.h"

class RenderStyle {
 protected:
  std::map<std::string, std::string> symbols_;
  std::map<std::string, std::string> colors_;

 public:
  RenderStyle();
  virtual ~RenderStyle() = default;
  virtual bool LoadFromFile(const std::string&) { return true; }

  std::string Symbol(const std::string& key) const;
  std::string Color(const std::string& key) const;
  std::string EnemyColor(RenderMode mode) const;
  std::string WallColor(RenderMode mode) const;
  std::string StatusColor(StatusType type, int count) const;
};

#endif
