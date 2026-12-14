#ifndef FILE_RENDER_STYLE_H_
#define FILE_RENDER_STYLE_H_

#include <string>

#include "render_style.h"

class FileRenderStyle : public RenderStyle {
 private:
  std::string ParseAnsi(const std::string& name) const;

 public:
  bool LoadFromFile(const std::string& filename);
};

#endif
