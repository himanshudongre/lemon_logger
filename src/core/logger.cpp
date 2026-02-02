#include "llf/logging.hpp"
#include "sinks.hpp"
#include <condition_variable>
#include <mutex>
#include <queue>
#include <sstream>
#include <thread>

namespace llf {

struct Logger::Impl {
  std::vector<std::shared_ptr<Sink>> sinks;
  std::mutex sinks_mutex;

  // Async machinery
  bool async_enabled = true;
  std::thread worker_thread;
  std::mutex queue_mutex;
  std::condition_variable queue_cv;
  std::queue<LogMessage> queue;
  std::atomic<bool> running{false};

  // Backpressure policy: default drop debug?
  // For now, strict basic queue.

  Impl() { StartWorker(); }

  ~Impl() { StopWorker(); }

  void StartWorker() {
    running = true;
    worker_thread = std::thread([this]() {
      while (running) {
        LogMessage msg;
        {
          std::unique_lock<std::mutex> lock(queue_mutex);
          queue_cv.wait(lock, [this]() { return !queue.empty() || !running; });

          if (!running && queue.empty())
            return;

          if (queue.empty())
            continue;

          msg = std::move(queue.front());
          queue.pop();
        }

        Dispatch(msg);
      }
    });
  }

  void StopWorker() {
    if (!running)
      return;

    {
      std::lock_guard<std::mutex> lock(queue_mutex);
      running = false;
    }
    queue_cv.notify_all();

    if (worker_thread.joinable()) {
      worker_thread.join();
    }
  }

  void Dispatch(const LogMessage &msg) {
    std::lock_guard<std::mutex> lock(sinks_mutex);
    for (auto &sink : sinks) {
      sink->Emit(msg);
    }
  }

  void Enqueue(LogMessage &&msg) {
    if (!async_enabled) {
      Dispatch(msg);
      return;
    }

    std::unique_lock<std::mutex> lock(queue_mutex);
    queue.push(std::move(msg));
    lock.unlock();
    queue_cv.notify_one();
  }
};

Logger &Logger::Get() {
  static Logger instance;
  return instance;
}

Logger::Logger() : impl_(std::make_unique<Impl>()) {}

Logger::~Logger() = default;

#include "llf/breadcrumbs.hpp"

// ... inside Init ...
void Logger::Init(LogLevel min_level) {
  SetMinLevel(min_level);
  // Add default console sink if none
  if (impl_->sinks.empty()) {
    AddSink(std::make_shared<ConsoleSink>());
  }
  // Always add breadcrumb sink for crash reporting context
  AddSink(std::make_shared<BreadcrumbSink>());
}

void Logger::AddSink(std::shared_ptr<Sink> sink) {
  std::lock_guard<std::mutex> lock(impl_->sinks_mutex);
  impl_->sinks.push_back(sink);
}

void Logger::Log(LogLevel level, const char *file, int line,
                 const std::string &msg, const std::vector<KeyValue> &kvs) {
  LogMessage log_msg;
  log_msg.level = level;
  log_msg.timestamp = std::chrono::system_clock::now();
  log_msg.file = file;
  log_msg.line = line;
  log_msg.message = msg;
  log_msg.kv_pairs = kvs;

  // Simple hash for thread id
  log_msg.thread_id = std::hash<std::thread::id>{}(std::this_thread::get_id());

  impl_->Enqueue(std::move(log_msg));
}

void Logger::Flush() {
  // Wait for queue to empty (rudimentary implementation)
  // Real implementation needs improved synchronization
  std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

} // namespace llf
