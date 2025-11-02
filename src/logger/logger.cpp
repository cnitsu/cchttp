#include "logger/logger.hpp"
using cchttp::log::Logger;

const std::string cchttp::log::kLogLevels[5] = {"[DEBUG]", "[INFO]", "[WARN]",
                                                "[ERROR]", "[FATAL]"};

Logger::Logger() {};
Logger::~Logger() {};

Logger &Logger::GetLogger() {
  static Logger instance;
  return instance;
}
