#pragma once

#pragma once
#include <iostream>
#include <string>
#include <string_view>

class Logger {
public:
  static constexpr std::size_t BUFFER_LIMIT = 64 * 1024;

  Logger() { _buffer.reserve(BUFFER_LIMIT + 1024); }

  ~Logger() { flush(); }

  Logger(Logger &&other) noexcept : _buffer(std::move(other._buffer)) {}
  Logger(const Logger &) = delete;
  Logger &operator=(const Logger &) = delete;

  void log(std::string const &info);

  void flush();

private:
  std::string _buffer;
};
