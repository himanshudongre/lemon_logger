#include "../src/core/bundle_writer.hpp" // For manual triggering
#include "llf/breadcrumbs.hpp"
#include "llf/llf.hpp"
#include "llf/logging.hpp"
#include <chrono>
#include <thread>

using namespace llf;

int main() {
  Logger::Get().Init();

  LOGI("Starting Breadcrumbs Demo");

  {
    SPAN("InitPhase");
    BREADCRUMB("Loading config", KV("attempt", 1));
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    LOGW("Config missing, using defaults");
  }

  // Simulate work
  for (int i = 0; i < 5; ++i) {
    BREADCRUMB("Processing item", KV("id", i));
    LOGD("Working...");
  }

  LOGE("Critical failure simulated!");

  // Manual bundle capture
  llf::BundleWriter::CaptureBundle("manual_trigger");

  return 0;
}
