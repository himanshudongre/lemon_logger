# Privacy & Security

Lemon Logger is designed with a "Safety First" philosophy. We assume that logs may contain sensitive user data, so we apply strict controls before any data leaves the local machine (e.g., to an LLM).

## Default Behavior
- **Local Only**: By default, logs and bundles are stored locally on disk.
- **No External Transmission**: No data is sent to cloud APIs unless explicitly configured.
- **No Source Code**: We never read or upload source code files.

## Privacy Controls

### 1. Allowlist (Positive Security Model)
When the LLM feature is enabled, **nothing** is sent to the model unless it is explicitly allowlisted.

**Example Config:**
```yaml
privacy:
  allowlist:
    context_keys:
      - "error_code"
      - "component_name"
      # "user_id" is NOT in this list, so it will be stripped.
```

### 2. Redaction
We apply regex-based redaction to all log messages before they enter the Bundle or LLM context.

**Built-in Patterns:**
- Email addresses
- IPv4/IPv6 addresses (optional)
- UUIDs (optional)
- Credit Card numbers (Luhn check)

### 3. Code Context
The `LLF_DISABLE_CODE_CONTEXT` flag (default on) ensures that even if an LLM asks for code, the system refuses to read files from disk.

## Recommendations
- **Do not log PII**: Avoid `LOGI("User {}", email)`. Use `LOGI("User logged in", KV("uid_hash", hash))`.
- **Review Bundles**: Before sharing a bundle `.zip`, inspect `incident.json` and `breadcrumbs.jsonl`.
