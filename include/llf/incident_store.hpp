#pragma once

#include "llf/incident.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

namespace llf {

class IncidentStore {
public:
  enum class SaveResult { NEW, DUPLICATE_UPDATED, ERROR };

  IncidentStore(const std::string &store_dir = "") {
    if (store_dir.empty()) {
      const char *home = std::getenv("HOME");
      if (home) {
        store_dir_ = std::filesystem::path(home) / ".llog" / "store";
      } else {
        store_dir_ = "./.llog/store";
      }
    } else {
      store_dir_ = store_dir;
    }
    std::filesystem::create_directories(store_dir_);
  }

  SaveResult Save(const nlohmann::json &incident_json) {
    if (!incident_json.contains("id"))
      return SaveResult::ERROR;

    // 1. Generate Signature
    std::string signature = GenerateSignature(incident_json);

    // 2. Hash signature for filename
    std::hash<std::string> hasher;
    std::string sig_hash = std::to_string(hasher(signature));

    std::filesystem::path file_path = store_dir_ / (sig_hash + ".json");

    nlohmann::json stored_incident;
    bool is_new = true;

    if (std::filesystem::exists(file_path)) {
      is_new = false;
      try {
        std::ifstream f(file_path);
        f >> stored_incident;
      } catch (...) {
        // Corrupt file? Overwrite.
        is_new = true;
      }
    }

    if (is_new) {
      stored_incident = incident_json;
      stored_incident["_meta"] = {
          {"signature", signature},
          {"first_seen", incident_json.value("timestamp_utc", "0")},
          {"last_seen", incident_json.value("timestamp_utc", "0")},
          {"count", 1}};
    } else {
      // Update
      stored_incident["_meta"]["last_seen"] =
          incident_json.value("timestamp_utc", "0");
      int count = stored_incident["_meta"].value("count", 1);
      stored_incident["_meta"]["count"] = count + 1;
      // Optionally update details if newer? Keep original for now.
    }

    try {
      std::ofstream f(file_path);
      f << stored_incident.dump(4);
      return is_new ? SaveResult::NEW : SaveResult::DUPLICATE_UPDATED;
    } catch (...) {
      return SaveResult::ERROR;
    }
  }

  std::vector<nlohmann::json> List() {
    std::vector<nlohmann::json> incidents;
    for (const auto &entry : std::filesystem::directory_iterator(store_dir_)) {
      if (entry.path().extension() == ".json") {
        try {
          std::ifstream f(entry.path());
          nlohmann::json j;
          f >> j;
          incidents.push_back(j);
        } catch (...) {
        }
      }
    }
    return incidents;
  }

private:
  std::filesystem::path store_dir_;
};

} // namespace llf
