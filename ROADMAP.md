# Lemon Logger Roadmap

## v0.1.0 "Great Logger"
Goal: Best-in-class lightweight logger, usable standalone.
- Core logger with levels, formatting, sinks (console + rotating file + null)
- Structured KV fields and JSONL sink
- Async mode with bounded queue and backpressure policies
- Sampling and rate limiting
- Context propagation keys (trace_id, request_id, etc)
- Examples: hello_logging
- Benchmarks: basic throughput and overhead
- Tests: basic logger correctness and thread-safety

## v0.2.0 "Flight Recorder"
Goal: Make debugging intermittent issues easy.
- Breadcrumbs ring buffer (per-thread + global)
- Scoped spans and breadcrumb API
- Bundle writer (dir format) with size limits and truncation
- Bundle contains incident.json (minimal), env.json, breadcrumbs.jsonl, recent_logs.jsonl
- Example: breadcrumbs_and_bundle
- Tests: bundle writer output and size bound behavior

## v0.3.0 "Incident Engine"
Goal: Standardize and dedupe incidents.
- Strict incident schema and validator
- Signature generation and fingerprinting
- Local store (SQLite optional) for signatures and history
- Basic clustering and "known vs new" classification
- CLI: llog analyze <bundle_dir> and llog validate <incident.json>
- Tests: schema validation and signature stability

## v0.4.0 "LLM Engine"
Goal: Provider-agnostic incident enrichment, safe by default.
- Provider interface and adapters:
  - OpenAI-compatible HTTP adapter
  - Local HTTP adapter
- Modes: off (default), on_demand, on_trigger, always (CI use)
- Enforced strict JSON output matching incident schema fields
- Fail-closed behavior on invalid model output
- Redaction and allowlist enforcement
- Caching by signature

## v0.5.0 "Crash Doctor"
Goal: Crash capture for Linux as an optional module.
- POSIX signal handler integration (opt-in build flag)
- Stacktrace capture and inclusion in bundle
- Symbolization hooks (offline first, symbol server optional)
- Example: crash_demo
- Tests: limited crash simulation where feasible, plus unit tests for stack formatting

## v0.6.0 "Integrations"
Goal: Remove repetitive human triage.
- CI log parsers (GitHub Actions first, then GitLab)
- MR comment markdown output for failures and incidents
- Jira and Slack payload generators (optional)
- Dedupe reporting: group repeated failures across runs

## Future
- Windows and macOS crash handlers
- QNX support module
- More sinks and transport: syslog, callback, UDP
- Advanced clustering, auto-bisect integration, regression detection by build range
