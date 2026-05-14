#include "Logger.h"

void Logger::log(const std::string &info) {
  _buffer += info;

  if (_buffer.size() >= BUFFER_LIMIT) {
    flush();
  }
}

void Logger::flush() {
  if (!_buffer.empty()) {
    std::cout.write(_buffer.data(), _buffer.size());
    _buffer.clear();
  }
}
