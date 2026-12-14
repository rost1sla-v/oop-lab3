#include "file_logger.h"

template <bool SplitFiles>
FileLogger<SplitFiles>::FileLogger(
    const std::array<bool, config::kLogLevelsCount>& levels)
    : enabled_levels_(levels) {
  bool any_enabled = false;
  for (bool enabled : enabled_levels_) {
    if (enabled) {
      any_enabled = true;
    }
  }
  if (!any_enabled) {
    return;
  }
  if constexpr (SplitFiles) {
    info_file_.open(config::kInfoLogFile, std::ios::app);
    error_file_.open(config::kErrorLogFile, std::ios::app);
  } else {
    info_file_.open(config::kAllLogFile, std::ios::app);
  }
}

template <bool SplitFiles>
std::string FileLogger<SplitFiles>::Prefix(LogLevel level) const {
  switch (level) {
    case LogLevel::kInfoProgram:
      return "[INFO_PROGRAM] ";
    case LogLevel::kInfoGame:
      return "[INFO_GAME] ";
    case LogLevel::kErrorProgram:
      return "[ERROR_PROGRAM] ";
    default:
      return "[ERROR_GAME] ";
  }
}

template <bool SplitFiles>
bool FileLogger<SplitFiles>::IsError(LogLevel level) const {
  return level == LogLevel::kErrorProgram || level == LogLevel::kErrorGame;
}

template <bool SplitFiles>
void FileLogger<SplitFiles>::WriteLine(std::ofstream& file,
                                       const std::string& line) {
  if (file.is_open()) {
    file << line;
    file.flush();
  }
}

template <bool SplitFiles>
void FileLogger<SplitFiles>::Log(LogLevel level, const std::string& message) {
  int index = static_cast<int>(level);
  if (index < 0 || index >= config::kLogLevelsCount ||
      !enabled_levels_[index]) {
    return;
  }
  std::string line = Prefix(level) + message + "\n";
  if constexpr (SplitFiles) {
    WriteLine(IsError(level) ? error_file_ : info_file_, line);
  } else {
    WriteLine(info_file_, line);
  }
}

template class FileLogger<true>;
template class FileLogger<false>;
