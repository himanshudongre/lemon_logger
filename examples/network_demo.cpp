#include "llf/logging.hpp"
#include "llf/network_sink.hpp"
#include <iostream>
#include <thread>
#include <vector>

void worker(int id) {
  for (int i = 0; i < 5; ++i) {
    LOGI("Worker thread reporting", llf::KV("id", id), llf::KV("iter", i));
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
}

int main(int argc, char **argv) {
  std::cout << "Starting Network Logging Demo..." << std::endl;

  // Initialize Logger
  llf::Logger::Get().Init(llf::LogLevel::DEBUG);

  std::string host = "127.0.0.1";
  int port = 9000;

  if (argc > 1)
    host = argv[1];
  if (argc > 2)
    port = std::stoi(argv[2]);

  std::cout << "Connecting to " << host << ":" << port << "..." << std::endl;

  // Add Network Sink
  auto net_sink = std::make_shared<llf::NetworkSink>(host, port);
  llf::Logger::Get().AddSink(net_sink);

  LOGI("Network sink initialized", llf::KV("host", host),
       llf::KV("port", port));

  std::vector<std::thread> threads;
  for (int i = 0; i < 3; ++i) {
    threads.emplace_back(worker, i);
  }

  for (auto &t : threads) {
    t.join();
  }

  LOGI("Demo complete. Flushing...");
  llf::Logger::Get().Flush();

  return 0;
}
