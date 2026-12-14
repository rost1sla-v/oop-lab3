#ifndef FILE_LOGGER_H_
#define FILE_LOGGER_H_

#include <array>
#include <fstream>
#include <string>

#include "constants.h"
#include "logger.h"

template <bool SplitFiles>
class FileLogger : public Logger {
 private:
  std::array<bool, config::kLogLevelsCount> enabled_levels_;
  std::ofstream info_file_;
  std::ofstream error_file_;

  std::string Prefix(LogLevel level) const;
  bool IsError(LogLevel level) const;
  void WriteLine(std::ofstream& file, const std::string& line);

 public:
  explicit FileLogger(const std::array<bool, config::kLogLevelsCount>& levels);
  void Log(LogLevel level, const std::string& message);
};

#endif
