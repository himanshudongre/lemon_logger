#include "llf/llf.hpp"
#include <chrono>
#include <thread>

using namespace llf;

int main() {
  // Initialize logger with default console sink
  Logger::Get().Init(LogLevel::DEBUG);

  LOGI("Hello, Lemon Logger!");

  // Test KV pairs
  LOGD("Debugging variable", KV("value", 42), KV("status", "ok"));

  // Test threading
  std::thread t([]() {
    LOGW("Warning from worker thread", KV("thread_status", "working"));
  });

  t.join();

  LOGE("Something went wrong", KV("error_code", 500));

  // Allow async logger to flush
  std::this_thread::sleep_for(std::chrono::seconds(1));
  return 0;
}
