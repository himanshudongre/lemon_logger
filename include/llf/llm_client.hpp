#pragma once

#include "llf/config.hpp"
#include <curl/curl.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

namespace llf {

class LLMClient {
public:
  LLMClient() {
    curl_global_init(CURL_GLOBAL_DEFAULT);
    config_ = Config::Load();
  }

  ~LLMClient() { curl_global_cleanup(); }

  std::string Query(const std::string &prompt) {
    if (config_.openai_api_key.empty()) {
      return "Error: API Key not found. Please set OPENAI_API_KEY env or "
             "create ~/.llog/config.json";
    }

    CURL *curl = curl_easy_init();
    if (!curl)
      return "Error: Failed to init CURL";

    std::string readBuffer;
    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    std::string auth = "Authorization: Bearer " + config_.openai_api_key;
    headers = curl_slist_append(headers, auth.c_str());

    nlohmann::json body;
    body["model"] = config_.model;
    body["messages"] = {{{"role", "user"}, {"content", prompt}}};

    std::string json_str = body.dump();

    curl_easy_setopt(curl, CURLOPT_URL,
                     (config_.openai_base_url + "/chat/completions").c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json_str.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
      readBuffer = "CURL Error: " + std::string(curl_easy_strerror(res));
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    return readBuffer;
  }

private:
  Config::Data config_;

  static size_t WriteCallback(void *contents, size_t size, size_t nmemb,
                              void *userp) {
    ((std::string *)userp)->append((char *)contents, size * nmemb);
    return size * nmemb;
  }
  std::string api_key_;
  std::string model_;
};

} // namespace llf
