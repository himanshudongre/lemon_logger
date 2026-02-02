#pragma once

// Public API for crash handling configuration
// Note: Actual handlers are platform specific.

namespace llf {
namespace crash {

void InstallHandlers();
void InstallSignalHandler(int signal);

} // namespace crash
} // namespace llf
