#include <arpa/inet.h>
#include <chrono>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <thread>
#include <unistd.h>
#include <vector>

namespace fs = std::filesystem;

const int PORT = 9000;
const int BUFFER_SIZE = 4096;

fs::path GetIncomingDir() {
  const char *home = std::getenv("HOME");
  fs::path dir = fs::path(home ? home : ".") / ".llog" / "incoming";
  fs::create_directories(dir);
  return dir;
}

void HandleClient(int client_fd) {
  char buffer[BUFFER_SIZE];
  std::string accumulator;
  fs::path incoming_dir = GetIncomingDir();

  // Generate a session file for this connection
  auto now = std::chrono::system_clock::now();
  auto now_t = std::chrono::system_clock::to_time_t(now);
  std::stringstream ss;
  ss << std::put_time(std::localtime(&now_t), "%Y%m%d_%H%M%S");
  std::string timestamp = ss.str();

  // Use thread ID to ensure uniqueness if multiple connections same second
  std::stringstream filename_ss;
  filename_ss << "session_" << timestamp << "_" << std::this_thread::get_id()
              << ".jsonl";

  fs::path log_file = incoming_dir / filename_ss.str();
  std::ofstream out_file(log_file, std::ios::app);

  std::cout << "Client connected. Logging to: " << log_file << std::endl;

  while (true) {
    int bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);
    if (bytes_read <= 0) {
      break; // Disconnected
    }
    buffer[bytes_read] = '\0';
    accumulator += buffer;

    size_t pos;
    while ((pos = accumulator.find('\n')) != std::string::npos) {
      std::string line = accumulator.substr(0, pos);
      if (!line.empty()) {
        // Verify it looks like JSON? For now, just dump it.
        out_file << line << "\n";
        out_file.flush();
        std::cout << "[RECV] " << line.substr(0, 50) << "..." << std::endl;
      }
      accumulator.erase(0, pos + 1);
    }
  }

  close(client_fd);
  std::cout << "Client disconnected." << std::endl;
}

int main() {
  int server_fd, client_fd;
  struct sockaddr_in address;
  int opt = 1;
  int addrlen = sizeof(address);

  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    return 1;
  }

  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
    perror("setsockopt");
    return 1;
  }

  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("bind failed");
    return 1;
  }

  if (listen(server_fd, 3) < 0) {
    perror("listen");
    return 1;
  }

  std::cout << "🍋 Universal Log Collector listening on port " << PORT
            << std::endl;
  std::cout << "Logs will be saved to " << GetIncomingDir() << std::endl;

  while (true) {
    if ((client_fd = accept(server_fd, (struct sockaddr *)&address,
                            (socklen_t *)&addrlen)) < 0) {
      perror("accept");
      continue;
    }
    std::thread(HandleClient, client_fd).detach();
  }

  return 0;
}
