# Architecture

Lemon Logger (LLF) is designed as a modular, layered system that provides high-performance logging, crash capture, and incident intelligence.

## System Overview

```mermaid
graph TD
    App[Application] --> API[Public API\nLOG*, BREADCRUMB, SPAN]
    
    subgraph Core ["Core Logger (Async)"]
        API --> Queue[Ring Buffer / Queue]
        Queue --> Worker[Worker Thread]
        Worker --> Sinks[Adjustable Sinks]
        Sinks --> Console
        Sinks --> File[Rotating File]
    end
    
    subgraph FlightRecorder ["Flight Recorder"]
        API --> Breadcrumbs[Breadcrumb Ring Buffer]
        Breadcrumbs --> Snapshot[Snapshot on Trigger]
    end
    
    subgraph CrashHandler ["Crash Doctor"]
        Signal[OS Signals] --> Handler[Signal Handler]
        Handler --> Stacktrace[Stacktrace Capture]
        Handler --> Snapshot
    end
    
    subgraph IncidentEngine ["Incident Engine"]
        Snapshot --> BundleWriter
        Stacktrace --> BundleWriter
        BundleWriter --> Bundle[Incident Bundle\n(JSON + Logs)]
    end
    
    subgraph Intelligence ["LLM Engine (Optional)"]
        Bundle --> Sanitizer[Redaction & Allowlist]
        Sanitizer --> LLM[LLM Provider]
        LLM --> Analysis[Incident Analysis JSON]
    end
```

## detailed Components

### 1. Core Logger
- **Async by Default**: Log messages are pushed to a lock-free (or authorized) queue to minimize impact on the application's hot path.
- **Structured**: All logs support arbitrary Key-Value pairs.
- **Sinks**: Pluggable destinations. Default includes `ConsoleSink` and `RotatingFileSink`.

### 2. Flight Recorder
- **Breadcrumbs**: Lightweight, high-frequency trace events stored in a circular buffer.
- **Spans**: Scoped events that track duration and context.
- **Trigger**: When a crash or anomaly occurs, the buffer is dumped to disk.

### 3. Crash Doctor
- **Signal Handling**: Captures `SIGSEGV`, `SIGABRT`, etc.
- **Safety**: Attempts to write bundles even in compromised states using pre-allocated buffers (planned) and minimal allocation.

### 4. Incident Engine
- **Bundles**: Standardized directory format containing `incident.json`, environment metadata, and logs.
- **Schema**: Strict JSON schema ensures interoperability with tools.

### 5. LLM Engine (Optional)
- **Privacy First**: Only allowlisted context matches are sent.
- **Provider Agnostic**: Supports OpenAI-compatible APIs and local endpoints.
- **Fail-Closed**: Invalid JSON responses are discarded.
