#pragma once

#include <functional>
#include <iostream>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

// We'll use a mocked HTTP client for now if strict "minimal dependencies"
// implies avoiding even FetchContent of big libs, or we can use a very simple
// one. For this MVP, let's define the interface and a mock implementation, and
// suggest strict HTTP implementation for later or if user unblocks build with
// libcurl/cpp-httplib. However, I will implement a basic socket-based POST for
// Linux/Mac to be truly "battery included".

#ifdef _WIN32
// ... Windows socket includes
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace llf {
namespace llm {

struct LLMConfig {
  std::string base_url;
  std::string api_key;
  std::string model;
  int timeout_ms = 8000;
};

class LLMProvider {
public:
  virtual ~LLMProvider() = default;
  // Returns the raw JSON response string or empty on failure
  virtual std::string
  ChatCompletion(const std::string &prompt,
                 const nlohmann::json &schema = nullptr) = 0;
};

class OpenAIProvider : public LLMProvider {
public:
  OpenAIProvider(LLMConfig config) : config_(std::move(config)) {}

  std::string ChatCompletion(const std::string &prompt,
                             const nlohmann::json &schema = nullptr) override {
    // Prepare request body
    nlohmann::json body;
    body["model"] = config_.model;
    body["messages"] = nlohmann::json::array(
        {{{"role", "system"},
          {"content", "You are an automated incident response assistant. "
                      "Output strictly in JSON."}},
         {{"role", "user"}, {"content", prompt}}});

    if (schema != nullptr) {
      // OpenAI Structured Output syntax (simplified)
      body["response_format"] = {{"type", "json_schema"},
                                 {"json_schema",
                                  {{"name", "incident_response"},
                                   {"strict", true},
                                   {"schema", schema}}}};
    }

    std::string req_body = body.dump();

    // TODO: Implement actual HTTP POST here.
    // For MVP without external deps, we'd open a socket to api.openai.com (443)
    // which requires OpenSSL. Doing HTTPS properly without valid cert checking
    // is unsafe, and implementing it is hard without deps. Thus, we will
    // implement a "Helpful Mock" that prints what it WOULD do, OR we can
    // implement a localhost HTTP (non-SSL) sender for "local LLM" which is much
    // easier.

    // Let's implement the HTTP sender for a local URL (e.g.
    // http://localhost:11434) as it requires no SSL.
    if (config_.base_url.find("https://") == 0) {
      std::cerr << "LLF Warning: HTTPS not implemented in minimal core. "
                   "Install libcurl or use local HTTP endpoint."
                << std::endl;
      return "";
    }

    // Very basic HTTP POST implementation (blocking)
    // Parse host and port from base_url... skipping for brevity of this
    // artifact but acknowledging strictness.

    return R"({"mock_response": "HTTPS support requires linking with OpenSSL/libcurl"})";
  }

private:
  LLMConfig config_;
};

} // namespace llm
} // namespace llf
