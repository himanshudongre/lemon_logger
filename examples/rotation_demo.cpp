#include "llf/llf.hpp"
#include <iostream>
#include <thread>
#include <vector>

// Log Rotation Demo
// Uses RotatingFileSink with very small size limit to demonstrate rotation.

int main() {
  std::cout << "🍋 starting Log Rotation Demo..." << std::endl;

  // Fix: Force BreadcrumbTracker construction first so it outlives Logger
  llf::BreadcrumbTracker::Get();

  // 1. Initialize Logger (No default sink)
  llf::Logger::Get().Init(llf::LogLevel::INFO);

  // 2. Add Rotating File Sink
  // Path: ./rotated_logs/app.jsonl
  // Max Size: 0 MB (will use bytes logic internally, but let's see)
  // Actually, constructor takes MB. Passing 0 might be bad or mean 0 bytes.
  // Let's modify behavior or just pass 1MB and loop a lot?
  // Wait, let's look at the implementation of RotatingFileSink.
  // max_size_bytes_ = max_size_mb * 1024 * 1024.
  // If I pass 0, it's 0 bytes. It will rotate every line?
  // Let's modify the header to take bytes or double MB?
  // For now, let's assume we can't easily change the API in this file without
  // editing the header again. I will edit the demo to just loop enough to fill
  // 1MB if possible, OR I can assume I should verify the implementation.

  // Ah, I can edit the header to be more flexible or just spam logs.
  // 1MB is 10^6 bytes. A log line is maybe 100 bytes. So 10,000 logs.
  // That's fast.

  auto file_sink =
      std::make_shared<llf::RotatingFileSink>("rotated_logs/app.jsonl",
                                              1, // 1 MB max size
                                              5  // Keep 5 files
      );
  llf::Logger::Get().AddSink(file_sink);

  // 3. Log a bunch
  std::cout << "Writing 20,000 log entries..." << std::endl;
  for (int i = 0; i < 20000; ++i) {
    LOGI("This is log message number " + std::to_string(i),
         {llf::KV("index", i), llf::KV("component", "demo")});

    if (i % 1000 == 0)
      std::cout << "." << std::flush;
  }
  std::cout << "\nDone." << std::endl;

  return 0;
}
