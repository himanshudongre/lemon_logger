# Integration Guide

This guide details how to integrate **Lemon Logger (LLF)** into your own C++ projects professionally.

## 1. Installation

### Option A: FetchContent (Recommended)
Add LLF directly to your `CMakeLists.txt`. It works as a lightweight, static library.

```cmake
include(FetchContent)

FetchContent_Declare(
    lemon_logger
    GIT_REPOSITORY https://github.com/your-repo/lemon_logger.git
    GIT_TAG        v0.1.0  # Use a specific tag for stability
)
FetchContent_MakeAvailable(lemon_logger)

# Link against the core library
target_link_libraries(YourApp PRIVATE llf_core)
```

### Option B: Vendor / Submodule
1. `git submodule add https://github.com/your-repo/lemon_logger external/lemon_logger`
2. `add_subdirectory(external/lemon_logger)`
3. `target_link_libraries(YourApp PRIVATE llf_core)`

## 2. Configuration Strategy

A professional application should not hardcode logging configuration. LLF supports standard environment variables to override defaults.

**Recommended Pattern:**

```cpp
// main.cpp
#include "llf/llf.hpp"

int main(int argc, char** argv) {
    // 1. Initialize Logger early
    // The Init() call respects LLF_MIN_LEVEL env var automatically if implemented,
    // otherwise pass your parsed non-cli config.
    llf::Logger::Get().Init(); 

    // 2. Install Crash Handlers
    #ifdef LLF_ENABLE_CRASH
        // Automatically captures stacktraces to ./llf_bundles
        llf::crash::InstallHandlers();
    #endif

    // 3. Your App Code...
    LOGI("Service Starting", KV("version", "1.0.0"));
    
    // ...
}
```

## 3. Tooling Integration

To give your team the "Supercharged" experience:

1. **Distribute `llf_analyze.py`**: Put this script in your repo's `scripts/` or `tools/` folder.
2. **Setup Wizard**: Run `python3 tools/llf_wizard.py` on your developer machines one time. This creates a `~/.llf_config.json` file.
3. **Usage**:
   - Trace logs are written to stdout and `./logs/` (if configured).
   - Crashes write bundles to `./llf_bundles/`.
   - Analyze crashes with: `python3 scripts/llf_analyze.py ./llf_bundles/latest`

## 4. Privacy & Compliance

If you are handling sensitive user data, ensure you configure the **Allowlist** in your production config (YAML) or use strict Redaction.

```yaml
# config.yaml
privacy:
  redaction:
    enabled: true
    patterns:
      - "\b\d{3}-\d{2}-\d{4}\b" # Example SSN
```

(Note: YAML config loading logic requires implementation in your app layer to pass into `Init`, or future LLF versions will auto-load `llf.yaml`).
