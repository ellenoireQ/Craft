#pragma once

#include <cstddef>
#include <deque>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

namespace craft {
class LogBuffer {
public:
  static constexpr std::size_t maxLines = 1000;

  static std::deque<std::string> &lines() {
    static std::deque<std::string> buffer;
    return buffer;
  }

  static void push(std::string line) {
    auto &buffer = lines();
    buffer.push_back(std::move(line));
    if (buffer.size() > maxLines)
      buffer.pop_front();
  }

  static void clear() { lines().clear(); }
};

} // namespace craft

#ifdef CRAFT_ENABLE_LOGGING
#define CRAFT_LOG(msg)                                                         \
  do {                                                                         \
    std::ostringstream craft_log_stream_;                                      \
    craft_log_stream_ << msg;                                                  \
    std::cout << "[Craft] " << craft_log_stream_.str() << std::endl;           \
    craft::LogBuffer::push(craft_log_stream_.str());                           \
  } while (0)
#else
#define CRAFT_LOG(msg) ((void)0)
#endif
