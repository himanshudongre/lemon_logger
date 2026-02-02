#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// Opaque handles
typedef void *llf_logger_t;

// Init
void llf_init();

// Log functions
void llf_log_debug(const char *msg);
void llf_log_info(const char *msg);
void llf_log_warn(const char *msg);
void llf_log_error(const char *msg);
void llf_log_fatal(const char *msg);

// KV pairs would be harder in clear C without varargs or builder pattern.
// For MVP simplest C API: raw messages.

void llf_breadcrumb(const char *cat, const char *msg);

#ifdef __cplusplus
}
#endif
