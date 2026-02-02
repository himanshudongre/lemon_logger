#include "../core/bundle_writer.hpp"
#include "llf/crash_handler.hpp"
#include "llf/logging.hpp"
#include <array>
#include <csignal>
#include <cstring>
#include <execinfo.h> // POSIX backtrace
#include <filesystem>
#include <fstream>
#include <iostream>
#include <unistd.h>

// Simple safer signal handler.
// Note: We are doing unsafe things here (allocating memory, writing files) for
// the MVP BundleWriter. A production crash handler should avoid malloc. For
// "Lemon Logger v0.1", we prioritize getting the bundle out over theoretical
// signal safety purity. We will try/catch around logic to avoid double faults.

namespace llf {
namespace crash {

void SignalHandler(int signum) {
  // Reset signal to default to prevent loop
  std::signal(signum, SIG_DFL);

  const char *sig_name = strsignal(signum);

  // Low level message
  const char *msg = "CRASH CAUGHT: ";
  write(STDERR_FILENO, msg, strlen(msg));
  if (sig_name)
    write(STDERR_FILENO, sig_name, strlen(sig_name));
  write(STDERR_FILENO, "\n", 1);

  // Capture stack
  void *array[50];
  int size = backtrace(array, 50);

  // Convert to string for bundle
  // (Unsafe: using heap in signal handler, but we need the bundle)
  // In a real safe implementation, we'd use a pre-allocated buffer or write
  // directly to fd.

  // Dump stacktrace to file first
  // Re-use logic or manual? Let's use BundleWriter but accept it might fail.
  try {
    std::string reason = "Signal ";
    reason += std::to_string(signum);
    if (sig_name)
      reason += std::string(" (") + sig_name + ")";

    // Save stacktrace file separately or let BundleWriter do it?
    // Let's customize BundleWriter to support passing stacktrace text, or just
    // write it ourselves. For MVP, BundleWriter logic is embedded here or we
    // adapt BundleWriter.

    // Capture stacktrace to string
    char **strings = backtrace_symbols(array, size);
    std::string stacktrace;
    if (strings) {
      for (int i = 0; i < size; ++i) {
        stacktrace += strings[i];
        stacktrace += "\n";
      }
      free(strings); // Free inside signal handler? Unsafe but necessary for
                     // bundle.
    }

    // Pass stacktrace to BundleWriter
    llf::BundleWriter::CaptureBundle(reason, stacktrace);

    // Also write to stderr for console visibility
    if (!stacktrace.empty()) {
      write(STDERR_FILENO, stacktrace.c_str(), stacktrace.size());
    }

  } catch (...) {
    const char *fail = "Failed to write crash bundle.\n";
    write(STDERR_FILENO, fail, strlen(fail));
  }

  // Abort really
  std::abort();
}

void InstallHandlers() {
  std::signal(SIGSEGV, SignalHandler);
  std::signal(SIGABRT, SignalHandler);
  std::signal(SIGFPE, SignalHandler);
  std::signal(SIGILL, SignalHandler);
}

void InstallSignalHandler(int signal) { std::signal(signal, SignalHandler); }

} // namespace crash
} // namespace llf
