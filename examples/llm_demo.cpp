#include "llf/llm_client.hpp"
#include "llf/logging.hpp"
#include <cstdlib>
#include <iostream>

int main() {
  llf::Logger::Get().Init();

  const char *env_key = std::getenv("OPENAI_API_KEY");
  if (!env_key) {
    LOGE("OPENAI_API_KEY not set.");
    std::cout << "Please set OPENAI_API_KEY environment variable." << std::endl;
    return 1;
  }

  LOGI("Initializing LLM Client...");
  llf::LLMClient client;

  std::string prompt = "Explain clearly why log rotation is important.";
  LOGI("Sending prompt", llf::KV("prompt", prompt));

  std::string response = client.Query(prompt);
  std::cout << "Response:\n" << response << std::endl;

  return 0;
}
