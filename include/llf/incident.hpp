#pragma once

#include <functional>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

namespace llf {

struct Incident {
  std::string id;
  std::string description;
  std::string severity; // INFO, WARNING, ERROR, FATAL
  std::string component;
  std::vector<std::string> stacktrace;
  nlohmann::json context;
};

// Simple schema validation
// Required fields: id, description, severity, component
inline bool ValidateIncident(const nlohmann::json &j, std::string &error) {
  if (!j.contains("id")) {
    error = "Missing 'id' field";
    return false;
  }
  if (!j.contains("description")) {
    error = "Missing 'description' field";
    return false;
  }
  if (!j.contains("severity")) {
    error = "Missing 'severity' field";
    return false;
  }
  if (!j.contains("component")) {
    error = "Missing 'component' field";
    return false;
  }
  return true;
}

// Generate signature based on component + stacktrace (or description if no
// stack)
inline std::string GenerateSignature(const nlohmann::json &j) {
  std::string fingerprint_base = j.value("component", "unknown");

  if (j.contains("stacktrace") && j["stacktrace"].is_array() &&
      !j["stacktrace"].empty()) {
    // deeper equality: use top 3 frames
    int frames = 0;
    for (const auto &frame : j["stacktrace"]) {
      fingerprint_base += "|" + frame.get<std::string>();
      if (++frames >= 3)
        break;
    }
  } else {
    // fallback to description
    fingerprint_base += "|" + j.value("description", "");
  }

  // Allow std::hash to weak collision check, or just return the base string for
  // readability in this MVP For production, we'd SHA256 this string.
  return fingerprint_base;
}

} // namespace llf
