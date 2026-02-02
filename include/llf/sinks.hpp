#pragma once

#include "llf/breadcrumbs.hpp"
#include "llf/logging.hpp"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>

namespace llf {

class ConsoleSink : public Sink {
public:
  void Emit(const LogMessage &msg) override {
    // Simple text format for MVP: [Level] msg {k=v}
    // TODO: Colors based on level

    std::time_t now_c = std::chrono::system_clock::to_time_t(msg.timestamp);
    std::cout << "[" << std::put_time(std::localtime(&now_c), "%T") << "] ";

    switch (msg.level) {
    case LogLevel::TRACE:
      std::cout << "[TRACE] ";
      break;
    case LogLevel::DEBUG:
      std::cout << "[DEBUG] ";
      break;
    case LogLevel::INFO:
      std::cout << "[INFO]  ";
      break;
    case LogLevel::WARNING:
      std::cout << "[WARN]  ";
      break;
    case LogLevel::ERROR:
      std::cout << "[ERROR] ";
      break;
    case LogLevel::FATAL:
      std::cout << "[FATAL] ";
      break;
    }

    std::cout << msg.message;

    if (!msg.kv_pairs.empty()) {
      std::cout << " {";
      for (size_t i = 0; i < msg.kv_pairs.size(); ++i) {
        std::cout << msg.kv_pairs[i].key << "=" << msg.kv_pairs[i].value;
        if (i < msg.kv_pairs.size() - 1)
          std::cout << ", ";
      }
      std::cout << "}";
    }

    std::cout << " (" << msg.file << ":" << msg.line << ")" << std::endl;
  }
};

class RotatingFileSink : public Sink {
public:
  RotatingFileSink(const std::string &path, size_t max_size_mb, int max_files)
      : path_(path), max_size_bytes_(max_size_mb * 1024 * 1024),
        max_files_(max_files) {
    OpenLogFile();
  }

  void Emit(const LogMessage &msg) override {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!file_.is_open())
      return;

    // Writing JSONL format as requested for file sink
    nlohmann::json j;
    j["ts"] = std::chrono::duration_cast<std::chrono::milliseconds>(
                  msg.timestamp.time_since_epoch())
                  .count();
    j["lvl"] = static_cast<int>(msg.level);
    j["msg"] = msg.message;
    j["file"] = msg.file;
    j["line"] = msg.line;
    j["tid"] = msg.thread_id;

    for (const auto &kv : msg.kv_pairs) {
      j[kv.key] = kv.value;
    }

    std::string line = j.dump() + "\n";
    file_ << line;
    file_.flush(); // Flush for safety, or optional

    current_size_ += line.size();
    if (current_size_ >= max_size_bytes_) {
      Rotate();
    }
  }

private:
  void OpenLogFile() {
    // Create directory if not exists
    std::filesystem::path p(path_);
    if (p.has_parent_path()) {
      std::filesystem::create_directories(p.parent_path());
    }

    file_.open(path_, std::ios::app);
    if (file_.is_open()) {
      current_size_ = std::filesystem::file_size(path_);
    }
  }

  void Rotate() {
    file_.close();

    std::filesystem::path p(path_);
    // Rename existing files: log.N -> log.N+1
    for (int i = max_files_ - 1; i >= 1; --i) {
      std::filesystem::path src = p.string() + "." + std::to_string(i);
      std::filesystem::path dst = p.string() + "." + std::to_string(i + 1);
      if (std::filesystem::exists(src)) {
        std::filesystem::rename(src, dst);
      }
    }

    // Rename current to log.1
    std::filesystem::path dst_1 = p.string() + ".1";
    std::filesystem::rename(p, dst_1);

    // Open new
    OpenLogFile();
    current_size_ = 0;
  }

  std::string path_;
  size_t max_size_bytes_;
  int max_files_;
  std::ofstream file_;
  size_t current_size_ = 0;
  std::mutex mutex_;
};

class BreadcrumbSink : public Sink {
public:
  void Emit(const LogMessage &msg) override {
    std::string level_str;
    switch (msg.level) {
    case LogLevel::TRACE:
      level_str = "TRACE";
      break;
    case LogLevel::DEBUG:
      level_str = "DEBUG";
      break;
    case LogLevel::INFO:
      level_str = "INFO";
      break;
    case LogLevel::WARNING:
      level_str = "WARN";
      break;
    case LogLevel::ERROR:
      level_str = "ERROR";
      break;
    case LogLevel::FATAL:
      level_str = "FATAL";
      break;
    }

    // Forward to breadcrumb tracker
    // We use "log" category for these automatic breadcrumbs
    llf::BreadcrumbTracker::Get().Add(level_str, msg.message, "log",
                                      msg.kv_pairs);
  }
};

} // namespace llf
