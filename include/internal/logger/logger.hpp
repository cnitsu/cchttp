#ifndef LOGGER_HPP_
#define LOGGER_HPP_

#include <chrono>
#include <format>
#include <fstream>
#include <iostream>
#include <string>

namespace cchttp {

namespace log {

enum LogLevel {
  kDebug,
  kInfo,
  kWarn,
  kError,
  kFatal,
};

extern const std::string kLogLevels[5];

class Logger {
private:
  std::string filename_;
  std::ofstream file_out_;

private:
  Logger();
  ~Logger();

  template <typename... Args>
  void Log(LogLevel level, std::string fmt, Args &&...args) {
    auto now = std::chrono::system_clock::now();
    auto time_str = std::format("{:%Y-%m-%d %H:%M:%S}", now);
    std::string fmt_str = "{} " + kLogLevels[level] + fmt;
    std::string log =
        std::vformat(fmt_str, std::make_format_args<>(time_str, args...));
    std::cout << log << "\n";
  }

public:
  static Logger &GetLogger();
  template <typename... Args> void Debug(std::string fmt, Args &&...args) {
    Log(kDebug, fmt, args...);
  }
  template <typename... Args> void Info(std::string fmt, Args &&...args) {
    Log(kInfo, fmt, args...);
  }
  template <typename... Args> void Warn(std::string fmt, Args &&...args) {
    Log(kWarn, fmt, args...);
  }
  template <typename... Args> void Error(std::string fmt, Args &&...args) {
    Log(kError, fmt, args...);
  }
  template <typename... Args> void Fatal(std::string fmt, Args &&...args) {
    Log(kFatal, fmt, args...);
  }
};

} // namespace log

} // namespace cchttp

#endif // !LOGGER_HPP_
