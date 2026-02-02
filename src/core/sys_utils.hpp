#pragma once

#include <cstdint>
#include <string>

// Platform specific includes
#if defined(__linux__) || defined(__APPLE__)
#include <sys/resource.h>
#include <unistd.h>
#endif

namespace llf {
namespace sys {

struct MemoryStats {
  uint64_t max_rss_kb = 0;
  uint64_t curr_rss_kb =
      0; // Not always available easily on all platforms without /proc
  bool valid = false;
};

inline MemoryStats GetMemoryUsage() {
  MemoryStats stats;
#if defined(__linux__) || defined(__APPLE__)
  struct rusage usage;
  if (getrusage(RUSAGE_SELF, &usage) == 0) {
// specific to Mac, ru_maxrss is in bytes. On Linux it's kilobytes.
#if defined(__APPLE__)
    stats.max_rss_kb = usage.ru_maxrss / 1024;
#else
    stats.max_rss_kb = usage.ru_maxrss;
#endif
    stats.valid = true;
  }
#endif
  return stats;
}

} // namespace sys
} // namespace llf
