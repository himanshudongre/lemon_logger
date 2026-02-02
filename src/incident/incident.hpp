#pragma once

#include <nlohmann/json.hpp>
#include <optional>
#include <string>
#include <vector>

namespace llf {
namespace incident {

struct Signature {
  std::string signature_id;
  std::string kind; // log, crash, anomaly, ci
  std::string stack_hash;
  std::string module;

  NLOHMANN_DEFINE_TYPE_INTRUSIVE(Signature, signature_id, kind, stack_hash,
                                 module)
};

struct Artifacts {
  std::string bundle_format;
  std::string bundle_path;
  // simplifying for MVP

  NLOHMANN_DEFINE_TYPE_INTRUSIVE(Artifacts, bundle_format, bundle_path)
};

struct Incident {
  std::string schema_version = "1.0.0";
  std::string incident_id;
  std::string timestamp_utc;
  std::string severity;
  std::string reason;
  std::string summary_human;

  Signature signature;
  Artifacts artifacts;

  // Optional fields not fully fleshed out in MVP structs yet
  nlohmann::json context;
  nlohmann::json symptoms;

  friend void to_json(nlohmann::json &j, const Incident &p) {
    j = nlohmann::json{{"schema_version", p.schema_version},
                       {"incident_id", p.incident_id},
                       {"timestamp_utc", p.timestamp_utc},
                       {"severity", p.severity},
                       {"reason", p.reason},
                       {"summary_human", p.summary_human},
                       {"signature", p.signature},
                       {"artifacts", p.artifacts}};
    if (!p.context.is_null())
      j["context"] = p.context;
    if (!p.symptoms.is_null())
      j["symptoms"] = p.symptoms;
  }

  friend void from_json(const nlohmann::json &j, Incident &p) {
    j.at("schema_version").get_to(p.schema_version);
    j.at("incident_id").get_to(p.incident_id);
    j.at("timestamp_utc").get_to(p.timestamp_utc);
    j.at("severity").get_to(p.severity);
    j.at("signature").get_to(p.signature);
    j.at("artifacts").get_to(p.artifacts);

    p.reason = j.value("reason", "unknown");
    p.summary_human = j.value("summary_human", "");

    if (j.contains("context"))
      p.context = j["context"];
    if (j.contains("symptoms"))
      p.symptoms = j["symptoms"];
  }
};

} // namespace incident
} // namespace llf
