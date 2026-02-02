# Configuration Reference

Lemon Logger supports configuration via a YAML file or Environment Variables.

## Core Settings

| Key | Env Var | Default | Description |
|-----|---------|---------|-------------|
| `core.min_level` | `LLF_MIN_LEVEL` | `info` | Minimum log level (trace, debug, info, warn, error, fatal) |
| `core.async.enabled` | `LLF_ASYNC` | `true` | Enable background logging thread |
| `core.async.queue_capacity` | `LLF_QUEUE_SIZE` | `8192` | Max messages in queue |

## Sinks

| Key | Description |
|-----|-------------|
| `sinks[].type` | `console`, `rotating_file`, `null` |
| `sinks[].format` | `text`, `json`, `jsonl` |
| `sinks[].path` | File path for file sink |
| `sinks[].max_size_mb` | Max file size before rotation |

## Bundle / Flight Recorder

| Key | Env Var | Default | Description |
|-----|---------|---------|-------------|
| `bundle.output_dir` | `LLF_BUNDLE_DIR` | `./llf_bundles` | Directory to save crash/incident bundles |
| `bundle.max_bundle_size_mb` | - | `25` | Hard limit on bundle size |

## LLM Engine

| Key | Env Var | Default | Description |
|-----|---------|---------|-------------|
| `llm.enabled` | `LLF_LLM_ENABLED` | `false` | Master switch for LLM features |
| `llm.provider` | - | - | Provider type (openai, local) |
| `llm.model` | `LLF_LLM_MODEL` | - | Model name (e.g. gpt-4) |
| `llm.base_url` | `LLF_LLM_URL` | - | API endpoint URL |
| `llm.api_key_env` | - | `OPENAI_API_KEY` | Env var containing the API key |

## Privacy

| Key | Description |
|-----|-------------|
| `privacy.allowlist.context_keys` | List of KV keys allowed to be sent to LLM |
| `privacy.redaction.enabled` | Enable regex redaction |
