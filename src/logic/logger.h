#ifndef LOGGER_H_
#define LOGGER_H_

#include <string>

#include "log_level.h"

class Logger {
 public:
  virtual ~Logger() = default;
  virtual void Log(LogLevel level, const std::string& message) = 0;
};

#endif
