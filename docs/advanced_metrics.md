# Advanced Metrics & Diagnostics

Lemon Logger goes beyond simple text logs. It captures system state to help you diagnose complex issues like memory leaks or performance regressions.

## Memory Usage Tracking

Starting with **v0.7**, every incident bundle automatically captures the **Maximum Resident Set Size (Max RSS)** of your process at the time of the crash.

### How it works
1. **Capture**: When `CaptureBundle` is triggered (manually or via crash), `llf` queries the OS (using `getrusage` on POSIX systems).
2. **Storage**: This is saved in `incident.json` under the `resources` object:
   ```json
   "resources": {
       "max_rss_kb": 1048576
   }
   ```
3. **Analysis**: The `llog-doctor` (or `llf_analyze.py`) passes this data to the LLM. The AI is instructed to look for signs of memory exhaustion (e.g. `bad_alloc` combined with high RSS).

## Performance Spans (Tracing)

Use `SPAN("operation_name")` to verify performance. The duration of spans is recorded in breadcrumbs.

```cpp
void ProcessRequest() {
    SPAN("ProcessRequest"); // Auto-measures duration
    // ...
}
```

The AI analyzer will notice if the crash happened inside a long-running span, potentially indicating a timeout or deadlock.
