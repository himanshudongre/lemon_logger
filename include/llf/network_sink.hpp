#pragma once

#include <nlohmann/json.hpp>

#include "llf/logging.hpp"
#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <mutex>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

namespace llf {

class NetworkSink : public Sink {
public:
  NetworkSink(const std::string &host, int port) : host_(host), port_(port) {
    Connect();
  }

  ~NetworkSink() override {
    if (sockfd_ != -1) {
      close(sockfd_);
    }
  }

  void Emit(const LogMessage &msg) override {
    std::lock_guard<std::mutex> lock(mutex_);
    if (sockfd_ == -1) {
      // Try reconnecting periodically or on execute?
      // For now, simple reconnect attempt
      if (!Connect()) {
        return;
      }
    }

    nlohmann::json j;
    j["ts"] = std::chrono::duration_cast<std::chrono::milliseconds>(
                  msg.timestamp.time_since_epoch())
                  .count();
    j["lvl"] = static_cast<int>(msg.level);
    j["msg"] = msg.message;
    j["file"] = msg.file;
    j["line"] = msg.line;
    j["tid"] = msg.thread_id;

    for (const auto &kv : msg.kv_pairs) {
      j[kv.key] = kv.value;
    }

    std::string payload = j.dump() + "\n";
    ssize_t sent = send(sockfd_, payload.c_str(), payload.size(), 0);
    if (sent < 0) {
      // Error sending, close and mark for reconnect
      close(sockfd_);
      sockfd_ = -1;
      // In a real system we might fallback or buffer
    }
  }

private:
  bool Connect() {
    sockfd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd_ < 0) {
      perror("socket creation failed");
      return false;
    }

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port_);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, host_.c_str(), &serv_addr.sin_addr) <= 0) {
      std::cerr << "Invalid address/ Address not supported" << std::endl;
      close(sockfd_);
      sockfd_ = -1;
      return false;
    }

    if (connect(sockfd_, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) <
        0) {
      // Silent fail commonly in loggers to avoid stdout spam, or print once
      // std::cerr << "Connection Failed" << std::endl;
      close(sockfd_);
      sockfd_ = -1;
      return false;
    }

    return true;
  }

  std::string host_;
  int port_;
  int sockfd_ = -1;
  std::mutex mutex_;
};

} // namespace llf
