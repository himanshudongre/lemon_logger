# Integration Guide

**Lemon Logger (LLF)** is designed to be a universal backend. While the core library is C++, the **Universal Collector** (`llog-server`) allows you to ingest logs from any application via TCP.

## 1. The Universal Collector

To start accepting logs from Python, Node.js, Go, etc., run the collector:

```bash
./build/apps/llog-server
# Listening on port 9000...
```

Logs will be saved to `~/.llog/incoming/`.

## 2. Language Examples

### 🐍 Python
Standard `logging` handler, or raw socket:

```python
import socket
import json
import time

def log(level, msg):
    payload = {
        "ts": int(time.time() * 1000),
        "lvl": level,
        "msg": msg,
        "lang": "python"
    }
    try:
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            s.connect(("127.0.0.1", 9000))
            s.sendall((json.dumps(payload) + "\n").encode('utf-8'))
    except Exception as e:
        print(f"Log failed: {e}")

log("INFO", "Hello from Python!")
```

### 📦 Node.js

```javascript
const net = require('net');

function log(level, msg) {
    const payload = JSON.stringify({
        ts: Date.now(),
        lvl: level,
        msg: msg,
        lang: "node"
    }) + '\n';

    const client = new net.Socket();
    client.connect(9000, '127.0.0.1', function() {
        client.write(payload);
        client.destroy();
    });
}

log("INFO", "Hello from Node.js!");
```

### 🦀 C++ (Native)
Use the native library for highest performance:

```cmake
FetchContent_Declare(
    lemon_logger
    GIT_REPOSITORY https://github.com/your-repo/lemon_logger.git
    GIT_TAG v1.0.0
)
target_link_libraries(YourApp PRIVATE llf_core)
```

```cpp
#include "llf/logging.hpp"
// ...
LOGI("Hello from C++");
```
