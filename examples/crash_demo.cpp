#include "../src/crash/crash_handler.hpp" // Internal include for demo or exposing public API
#include "llf/llf.hpp"
#include "llf/logging.hpp"
#include <chrono>
#include <thread>

using namespace llf;

int main() {
  Logger::Get().Init();

  // Manually install handlers since we don't have a public Init() wrapping it
  // yet
  crash::InstallHandlers();

  LOGI("Starting Crash Demo");
  LOGW("This app will crash in 3 seconds...");

  std::this_thread::sleep_for(std::chrono::seconds(1));
  LOGI("Counting down: 2");
  std::this_thread::sleep_for(std::chrono::seconds(1));
  LOGI("Counting down: 1");
  std::this_thread::sleep_for(std::chrono::seconds(1));

  LOGF("CRASHING NOW!");

  // Dereference null pointer
  int *bad_ptr = nullptr;
  *bad_ptr = 42;

  return 0;
}
