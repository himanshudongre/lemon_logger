#pragma once

#include <atomic>
#include <chrono>
#include <functional>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

namespace llf {

enum class LogLevel { TRACE, DEBUG, INFO, WARNING, ERROR, FATAL };

struct KeyValue {
  std::string key;
  std::string value;

  KeyValue(std::string k, std::string v)
      : key(std::move(k)), value(std::move(v)) {}

  template <typename T> KeyValue(std::string k, T v) : key(std::move(k)) {
    if constexpr (std::is_arithmetic_v<T>) {
      value = std::to_string(v);
    } else {
      value = std::string(v);
    }
  }
};

// Helper for KV pairs
template <typename T> KeyValue KV(std::string key, T value) {
  return KeyValue(std::move(key), std::move(value));
}

struct LogMessage {
  LogLevel level;
  std::chrono::system_clock::time_point timestamp;
  std::string file;
  int line;
  std::string message;
  std::vector<KeyValue> kv_pairs;
  size_t thread_id;
};

// Abstract Sink Interface
class Sink {
public:
  virtual ~Sink() = default;
  virtual void Emit(const LogMessage &msg) = 0;
};

// Core Logger Class
class Logger {
public:
  static Logger &Get();

  void Init(LogLevel min_level = LogLevel::INFO);
  void AddSink(std::shared_ptr<Sink> sink);
  void Log(LogLevel level, const char *file, int line, const std::string &msg,
           const std::vector<KeyValue> &kvs = {});

  // Configuration
  void SetMinLevel(LogLevel level) { min_level_ = level; }
  LogLevel GetMinLevel() const { return min_level_; }
  void Flush();

private:
  Logger();
  ~Logger();

  // Non-copyable/moveable
  Logger(const Logger &) = delete;
  Logger &operator=(const Logger &) = delete;

  struct Impl;
  std::unique_ptr<Impl> impl_;
  std::atomic<LogLevel> min_level_{LogLevel::INFO};
};

} // namespace llf

// Macros
#define LLF_LOG(level, msg, ...)                                               \
  if (llf::Logger::Get().GetMinLevel() <= level) {                             \
    llf::Logger::Get().Log(level, __FILE__, __LINE__, msg, {__VA_ARGS__});     \
  }

#define LOGT(msg, ...) LLF_LOG(llf::LogLevel::TRACE, msg, ##__VA_ARGS__)
#define LOGD(msg, ...) LLF_LOG(llf::LogLevel::DEBUG, msg, ##__VA_ARGS__)
#define LOGI(msg, ...) LLF_LOG(llf::LogLevel::INFO, msg, ##__VA_ARGS__)
#define LOGW(msg, ...) LLF_LOG(llf::LogLevel::WARNING, msg, ##__VA_ARGS__)
#define LOGE(msg, ...) LLF_LOG(llf::LogLevel::ERROR, msg, ##__VA_ARGS__)
#define LOGF(msg, ...) LLF_LOG(llf::LogLevel::FATAL, msg, ##__VA_ARGS__)
