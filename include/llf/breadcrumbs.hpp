#pragma once

#include "llf/logging.hpp"
#include <atomic>
#include <deque>
#include <mutex>
#include <thread>
#include <vector>

namespace llf {

struct Breadcrumb {
  std::string level;
  std::string message;
  std::string category;
  std::vector<KeyValue> data;
  std::chrono::system_clock::time_point timestamp;
  size_t thread_id;

  Breadcrumb() = default;
  Breadcrumb(std::string lvl, std::string msg, std::string cat)
      : level(std::move(lvl)), message(std::move(msg)),
        category(std::move(cat)), timestamp(std::chrono::system_clock::now()) {
    thread_id = std::hash<std::thread::id>{}(std::this_thread::get_id());
  }
};

class BreadcrumbTracker {
public:
  static BreadcrumbTracker &Get();

  void Add(std::string level, std::string message, std::string category,
           std::vector<KeyValue> data = {});
  std::vector<Breadcrumb> GetSnapshot();

  // Per-thread storage
  static void AddThreadLocal(std::string level, std::string message,
                             std::string category,
                             std::vector<KeyValue> data = {});
  static std::vector<Breadcrumb> GetThreadSnapshot();

private:
  BreadcrumbTracker() = default;

  std::mutex mutex_;
  std::deque<Breadcrumb> global_buffer_;
  const size_t max_global_crumbs_ = 512;
};

// Thread local storage
// Note: In a real implementation we might want a way to iterate ALL thread
// locals on crash, which requires a registry of thread_locals. For MVP, we'll
// stick to Global + Current Thread.

#define BREADCRUMB(msg, ...)                                                   \
  llf::BreadcrumbTracker::Get().Add("INFO", msg, "default", {__VA_ARGS__})

#define BREADCRUMB_CAT(cat, msg, ...)                                          \
  llf::BreadcrumbTracker::Get().Add("INFO", msg, cat, {__VA_ARGS__})

// Scoped Span for automatic start/end breadcrumbs
class ScopedSpan {
public:
  ScopedSpan(std::string name) : name_(std::move(name)) {
    llf::BreadcrumbTracker::Get().Add("INFO", "Start: " + name_, "span");
  }
  ~ScopedSpan() {
    llf::BreadcrumbTracker::Get().Add("INFO", "End: " + name_, "span");
  }

private:
  std::string name_;
};

#define SPAN(name) llf::ScopedSpan _span_##__LINE__(name)

} // namespace llf
