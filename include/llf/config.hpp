#pragma once

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>
#include <string>

namespace llf {

class Config {
public:
  struct Data {
    std::string openai_api_key;
    std::string openai_base_url = "https://api.openai.com/v1";
    std::string model = "gpt-3.5-turbo";
  };

  static Data Load() {
    Data data;

    // 1. Load from file (~/.llog/config.json)
    namespace fs = std::filesystem;
    const char *home = std::getenv("HOME");
    if (home) {
      fs::path config_path = fs::path(home) / ".llog" / "config.json";
      if (fs::exists(config_path)) {
        try {
          std::ifstream f(config_path);
          nlohmann::json j;
          f >> j;

          if (j.contains("openai_api_key"))
            data.openai_api_key = j["openai_api_key"];
          if (j.contains("openai_base_url"))
            data.openai_base_url = j["openai_base_url"];
          if (j.contains("model"))
            data.model = j["model"];
        } catch (...) {
        }
      }
    }

    // 2. Override with Env Vars
    const char *env_key = std::getenv("OPENAI_API_KEY");
    if (env_key)
      data.openai_api_key = env_key;

    return data;
  }
};

} // namespace llf
