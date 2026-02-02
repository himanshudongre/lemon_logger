# 🍋 Lemon Logger (LLF)

**The "Supercharged" C++17 Logging Framework**

Lemon Logger isn't just a logger. It's an **Incident Response System** for your C++ applications. It captures not just what happened, but **why** it happened.

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

## Key Features

- **🚀 Remote Sink (TCP)**: Ship logs to central collectors.
- **📼 Flight Recorder**: Always-on circular buffers capture "Breadcrumbs" before the crash.
- **🚑 Crash Doctor**: Catches `SIGSEGV`/`SIGABRT` and saves a "Black Box" bundle with stacktraces.
- **🔥 Incident Engine**: Validates, signatures, and deduplicates incidents locally.
- **🧠 AI Ready**: Built-in client to query OpenAI-compatible APIs for log analysis.

## Quick Start

### 1. Build
```bash
mkdir build && cd build
cmake -DLLF_ENABLE_LLM=ON ..
cmake --build .
```

### 2. Configuration (Optional)
Create `~/.llog/config.json` to store your API keys:
```json
{
  "openai_api_key": "sk-...",
  "model": "gpt-4o"
}
```

### 3. Usage (CLI)
The `llog` CLI tool is your swiss-army knife for incident management.

```bash
# Validate an incident file
./tools/cli/llog validate incident.json

# Analyze and generate a signature
./tools/cli/llog analyze incident.json

# Save to local store (deduplicates based on signature)
./tools/cli/llog save incident.json

# List known incidents
./tools/cli/llog list
```

## Demos
- `examples/crash_demo`: triggers a crash and generating a bundle.
- `examples/network_demo`: Sends logs to a simple TCP server.
- `examples/llm_demo`: Queries an LLM (requires config or env var).

## License
MIT
