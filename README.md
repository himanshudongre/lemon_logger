# 🍋 Lemon Logger (LLF)

**The "Supercharged" C++17 Logging Framework**

Lemon Logger isn't just a logger. It's an **Incident Response System** for your C++ applications. It captures not just what happened, but **why** it happened, using flight recorder breadcrumbs, crash handling, and AI-powered analysis.

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

## Key Features

- **🚀 High Performance**: Async, non-blocking, structured logging (`KV`).
- **📼 Flight Recorder**: Always-on circular buffers capture the context *before* the crash.
- **🚑 Crash Doctor**: Catches `SIGSEGV` / `SIGABRT` and saves a "Black Box" bundle.
- **🧠 AI Analysis**: Automated Root Cause Analysis using OpenAI, Gemini, Claude, or Ollama.
- **📊 Rich Reports**: Generates interactive HTML reports with memory allocation graphs.

## Quick Start

### 1. Build
```bash
mkdir build && cd build
cmake -DLLF_ENABLE_CRASH=ON ..
cmake --build .
```

### 2. Configure AI
```bash
python3 tools/llf_wizard.py
```

### 3. Run & Analyze
```bash
# Run your app (example)
./examples/crash_demo

# Analyze the result
../tools/llog-doctor
```

## Documentation

- **[Integration Guide](INTEGRATION.md)**: How to add LLF to your project.
- **[Architecture](docs/architecture.md)**: How it works under the hood.
- **[Advanced Metrics](docs/advanced_metrics.md)**: Memory tracking and performance.
- **[Configuration](docs/config_reference.md)**: YAML config options.
- **[Privacy](docs/privacy.md)**: Redaction and allowlisting.
- **[Contributing](CONTRIBUTING.md)**: How to help better the project.

## License
MIT
