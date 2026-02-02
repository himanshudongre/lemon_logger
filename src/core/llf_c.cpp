#include "llf/llf_c.h"
#include "llf/breadcrumbs.hpp"
#include "llf/logging.hpp"

extern "C" {

void llf_init() { llf::Logger::Get().Init(); }

void llf_log_debug(const char *msg) { LOGD(std::string(msg)); }

void llf_log_info(const char *msg) { LOGI(std::string(msg)); }

void llf_log_warn(const char *msg) { LOGW(std::string(msg)); }

void llf_log_error(const char *msg) { LOGE(std::string(msg)); }

void llf_log_fatal(const char *msg) { LOGF(std::string(msg)); }

void llf_breadcrumb(const char *cat, const char *msg) {
  BREADCRUMB_CAT(std::string(cat), std::string(msg));
}
}
