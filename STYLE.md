# Lemon Logger Style Guide

## C++ standard
- C++17 for core.
- Avoid non-portable compiler extensions unless behind platform guards.

## Formatting
- Follow Google C++ Style Guide.
- 2 spaces indent.
- 80 to 100 column soft limit. Prefer readability.
- Use clang-format with a checked-in config file when implemented.

## Naming
- Namespaces: `llf` for public API.
- Public types: `PascalCase` (e.g., `Logger`, `Incident`).
- Functions: `PascalCase` for public API, `snake_case` for internal helpers is acceptable but be consistent.
- Files: `snake_case.cpp/.hpp`.

## Headers
- All public headers live under `include/llf/`.
- Provide a single convenience header: `include/llf/llf.hpp`.
- Include order: related header, project headers, standard headers.

## Error handling
- Prefer `Status` or `StatusOr<T>` style return values for non-fatal errors.
- Avoid exceptions in hot paths.
- Crash module may use platform APIs, but keep failure modes explicit.

## Concurrency
- Any shared data structure must define thread-safety guarantees.
- Avoid global mutable state unless guarded and documented.
- Logger async queue must be bounded. Document backpressure.

## Performance
- Logging hot path should avoid heap allocation where possible.
- Provide compile-time stripping by log level for minimal builds.
- Avoid heavy dependencies in the default build.

## Security and privacy
- Default behavior: do not include source code in bundles or LLM input.
- Only allowlisted keys are eligible for LLM context.
- Redaction runs before any external emission.

## Testing
- Use a lightweight unit test framework.
- Tests must run in CI quickly and deterministically.
- Provide at least: thread-safety test, schema validation test, bundle writer test.

## Documentation
- Every public API header must have concise Doxygen style comments.
- README must include quick start and examples for common builds and configs.
