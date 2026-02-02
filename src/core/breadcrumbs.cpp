#include "llf/breadcrumbs.hpp"

namespace llf {

BreadcrumbTracker &BreadcrumbTracker::Get() {
  static BreadcrumbTracker instance;
  return instance;
}

void BreadcrumbTracker::Add(std::string level, std::string message,
                            std::string category, std::vector<KeyValue> data) {
  Breadcrumb crumb(std::move(level), std::move(message), std::move(category));
  crumb.data = std::move(data);

  std::lock_guard<std::mutex> lock(mutex_);
  global_buffer_.push_back(std::move(crumb));
  if (global_buffer_.size() > max_global_crumbs_) {
    global_buffer_.pop_front();
  }
}

std::vector<Breadcrumb> BreadcrumbTracker::GetSnapshot() {
  std::lock_guard<std::mutex> lock(mutex_);
  return {global_buffer_.begin(), global_buffer_.end()};
}

// Thread local implementation
// Implementation note: Capturing thread locals from *other* threads during a
// crash is hard without a registry. For MVP we only use the global buffer for
// the bundle unless we add registration. Let's implement a simple thread local
// buffer that is accessible only to the thread itself.

thread_local std::deque<Breadcrumb> tls_buffer;
const size_t MAX_TLS_CRUMBS = 100;

void BreadcrumbTracker::AddThreadLocal(std::string level, std::string message,
                                       std::string category,
                                       std::vector<KeyValue> data) {
  Breadcrumb crumb(std::move(level), std::move(message), std::move(category));
  crumb.data = std::move(data);

  tls_buffer.push_back(std::move(crumb));
  if (tls_buffer.size() > MAX_TLS_CRUMBS) {
    tls_buffer.pop_front();
  }

  // Also add to global for now so we don't lose it in the bundle if we can't
  // scrape threads
  Get().Add(crumb.level, crumb.message, crumb.category, crumb.data);
}

std::vector<Breadcrumb> BreadcrumbTracker::GetThreadSnapshot() {
  return {tls_buffer.begin(), tls_buffer.end()};
}

} // namespace llf
