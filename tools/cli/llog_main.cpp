#include "llf/incident.hpp"
#include "llf/incident_store.hpp"
#include "llf/logging.hpp"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

int Validate(const std::string &path) {
  try {
    std::ifstream f(path);
    if (!f.is_open()) {
      std::cerr << "Error: Could not open file " << path << std::endl;
      return 1;
    }

    nlohmann::json j;
    f >> j;

    std::string error;
    if (llf::ValidateIncident(j, error)) {
      std::cout << "Validation successful: " << path << std::endl;
      return 0;
    } else {
      std::cerr << "Validation failed: " << error << std::endl;
      return 1;
    }
  } catch (const std::exception &e) {
    std::cerr << "JSON Parsing Error: " << e.what() << std::endl;
    return 1;
  }
}

int Analyze(const std::string &path) {
  try {
    std::ifstream f(path);
    if (!f.is_open()) {
      std::cerr << "Error: Could not open file " << path << std::endl;
      return 1;
    }
    nlohmann::json j;
    f >> j;

    // Generate signature
    std::string sig = llf::GenerateSignature(j);
    std::cout << "Incident Signature: " << sig << std::endl;
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Error analyzing file: " << e.what() << std::endl;
    return 1;
  }
}

int Save(const std::string &path) {
  try {
    std::ifstream f(path);
    if (!f.is_open()) {
      std::cerr << "Error: Could not open file " << path << std::endl;
      return 1;
    }
    nlohmann::json j;
    f >> j;

    llf::IncidentStore store; // Uses default or ENV location
    auto result = store.Save(j);

    if (result == llf::IncidentStore::SaveResult::NEW) {
      std::cout << "Incident saved (NEW)." << std::endl;
    } else if (result == llf::IncidentStore::SaveResult::DUPLICATE_UPDATED) {
      std::cout << "Incident saved (DUPLICATE - Updated count)." << std::endl;
    } else {
      std::cerr << "Error saving incident." << std::endl;
      return 1;
    }
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Error saving file: " << e.what() << std::endl;
    return 1;
  }
}

int List() {
  llf::IncidentStore store;
  auto incidents = store.List();
  std::cout << "Known Incidents: " << incidents.size() << "\n";
  std::cout << "--------------------------------------------------\n";
  for (const auto &inc : incidents) {
    int count = inc["_meta"].value("count", 1);
    std::string sig = inc["_meta"].value("signature", "unknown");
    std::string desc = inc.value("description", "no description");
    std::cout << "[" << count << "x] " << desc << " (Sig: " << sig << ")\n";
  }
  return 0;
}

int main(int argc, char **argv) {
  if (argc < 2) {
    std::cerr
        << "Usage: llog <command> [args...]\n"
        << "Commands:\n"
        << "  validate <incident.json>   Validate an incident file\n"
        << "  analyze <incident.json>    Generate signature for an incident\n"
        << "  save <incident.json>       Save incident to local store "
           "(deduplicated)\n"
        << "  list                       List stored incidents\n";
    return 1;
  }

  std::string command = argv[1];
  if (command == "validate") {
    if (argc < 3) {
      std::cerr << "Usage: llog validate <incident.json>\n";
      return 1;
    }
    return Validate(argv[2]);
  } else if (command == "analyze") {
    if (argc < 3) {
      std::cerr << "Usage: llog analyze <incident.json>\n";
      return 1;
    }
    return Analyze(argv[2]);
  } else if (command == "save") {
    if (argc < 3) {
      std::cerr << "Usage: llog save <incident.json>\n";
      return 1;
    }
    return Save(argv[2]);
  } else if (command == "list") {
    return List();
  } else {
    std::cerr << "Unknown command: " << command << std::endl;
    return 1;
  }
}
