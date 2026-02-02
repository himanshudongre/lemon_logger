#pragma once

#include "llf/breadcrumbs.hpp"
#include "llf/logging.hpp"
#include "sys_utils.hpp"
#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>
#include <sstream>

namespace llf {

class BundleWriter {
public:
  struct Options {
    std::string output_dir;
    size_t max_size_mb;

    Options() : output_dir("./llf_bundles"), max_size_mb(25) {}
  };

  static void CaptureBundle(const std::string &reason,
                            const std::string &stacktrace = "",
                            const Options &opts = {}) {
    namespace fs = std::filesystem;

    // 1. Prepare Data
    auto now = std::chrono::system_clock::now();
    auto timestamp =
        std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch())
            .count();

    // precise timestamp for folder name for directory
    auto now_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&now_t), "%Y%m%d_%H%M%S");

    // Memory Stats
    auto mem_stats = sys::GetMemoryUsage();

    fs::path bundle_path = fs::path(opts.output_dir) / ss.str();
    // Use error code version of create_directories to avoid exception if
    // possible
    std::error_code ec;
    fs::create_directories(bundle_path, ec);
    if (ec) {
      // fallback?
      return;
    }

    // 1. Write incident.json
    try {
      nlohmann::json incident;
      incident["incident_id"] = ss.str();
      incident["timestamp_utc"] =
          std::to_string(std::chrono::duration_cast<std::chrono::seconds>(
                             now.time_since_epoch())
                             .count());
      incident["reason"] = reason;
      incident["summary_human"] = "Automated capture: " + reason;

      if (mem_stats.valid) {
        incident["resources"] = {{"max_rss_kb", mem_stats.max_rss_kb}};
      }

      std::ofstream f(bundle_path / "incident.json");
      f << incident.dump(4);
    } catch (...) {
    }

    // 2. Write env.json
    try {
      nlohmann::json env;
      env["os"] = "Linux/Mac";
      std::ofstream f(bundle_path / "env.json");
      f << env.dump(4);
    } catch (...) {
    }

    // 3. Write stacktrace.txt
    if (!stacktrace.empty()) {
      try {
        std::ofstream f(bundle_path / "stacktrace.txt");
        f << stacktrace;
      } catch (...) {
      }
    }

    // 4. Write breadcrumbs.jsonl
    try {
      std::ofstream f(bundle_path / "breadcrumbs.jsonl");
      auto crumbs = BreadcrumbTracker::Get().GetSnapshot();
      for (const auto &c : crumbs) {
        nlohmann::json j;
        j["level"] = c.level;
        j["msg"] = c.message;
        j["cat"] = c.category;
        j["tid"] = c.thread_id;
        j["ts"] = std::chrono::duration_cast<std::chrono::milliseconds>(
                      c.timestamp.time_since_epoch())
                      .count();
        for (const auto &kv : c.data) {
          j[kv.key] = kv.value;
        }
        f << j.dump() << "\n";
      }
    } catch (...) {
    }

    // Safe logging
    fprintf(stderr, "🍋 Bundle captured at %s\n", bundle_path.string().c_str());
  }
};

} // namespace llf
