#include "llf/logging.hpp"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

// Simple validation logic
bool Validate(const std::string &path) {
  try {
    std::ifstream f(path);
    if (!f.is_open()) {
      std::cerr << "Error: Could not open file " << path << std::endl;
      return false;
    }

    nlohmann::json j;
    f >> j;

    // Check required fields based on schema
    // "required": ["incident_id", "timestamp_utc", "severity", "signature",
    // "summary_human", "artifacts"]

    const std::vector<std::string> required = {"incident_id",   "timestamp_utc",
                                               "severity",      "signature",
                                               "summary_human", "artifacts"};

    bool ok = true;
    for (const auto &field : required) {
      if (!j.contains(field)) {
        std::cerr << "Validation Error: Missing required field '" << field
                  << "'" << std::endl;
        ok = false;
      }
    }

    if (j.contains("signature")) {
      if (!j["signature"].contains("signature_id") ||
          !j["signature"].contains("kind")) {
        std::cerr << "Validation Error: 'signature' missing required sub-fields"
                  << std::endl;
        ok = false;
      }
    }

    return ok;
  } catch (const std::exception &e) {
    std::cerr << "JSON Parsing Error: " << e.what() << std::endl;
    return false;
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    std::cerr << "Usage: llog <command> [args...]\n"
              << "Commands:\n"
              << "  validate <incident.json>   Validate an incident file\n";
    return 1;
  }

  std::string command = argv[1];
  if (command == "validate") {
    if (argc < 3) {
      std::cerr << "Usage: llog validate <incident.json>\n";
      return 1;
    }
    std::string file = argv[2];
    if (Validate(file)) {
      std::cout << "Validation successful: " << file << std::endl;
      return 0;
    } else {
      std::cout << "Validation failed: " << file << std::endl;
      return 1;
    }
  } else {
    std::cerr << "Unknown command: " << command << std::endl;
    return 1;
  }
}
