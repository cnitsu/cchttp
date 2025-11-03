#include "logger/logger.hpp"
using cchttp::log::Logger;

const std::string cchttp::log::kLogLevels[5] = {
    "[\033[36mDEBUG\033[0m]", "[\033[32mINFO\033[0m]", "[\033[33mWARN\033[0m]",
    "[\033[31mERROR\033[0m]", "[\033[1;31mFATAL\033[0m]"};

Logger::Logger() {};
Logger::~Logger() {};

Logger &Logger::GetLogger() {
  static Logger instance;
  return instance;
}
