#include "file_render_style.h"

#include <fstream>

std::string FileRenderStyle::ParseAnsi(const std::string& name) const {
  if (name == "red") return "\033[31m";
  if (name == "green") return "\033[92m";
  if (name == "yellow") return "\033[93m";
  if (name == "orange") return "\033[38;5;208m";
  if (name == "magenta") return "\033[35m";
  if (name == "cyan") return "\033[36m";
  if (name == "bright_cyan") return "\033[96m";
  if (name == "gray") return "\033[90m";
  if (name == "dark_gray") return "\033[38;5;244m";
  if (name == "white") return "\033[37m";
  if (name == "bright_white") return "\033[97m";
  return "";
}

bool FileRenderStyle::LoadFromFile(const std::string& filename) {
  std::ifstream in(filename);
  if (!in.is_open()) {
    return false;
  }
  std::string key, sym, col;
  while (in >> key >> sym >> col) {
    std::string ansi = ParseAnsi(col);
    if (ansi.empty()) {
      return false;
    }
    if (symbols_.count(key) > 0) symbols_[key] = sym;
    if (colors_.count(key) > 0) colors_[key] = ansi;
  }
  return true;
}
