#include "VehicleProfiles.h"

namespace {
using T = TriggerSensorType;
using C = Confidence;
constexpr const char *HALTECH = "Haltech support KB (tuning reference)";

// brand, model, engine, ckpType, cmpType, N, M, cmpCount, cmpW, cmpW2, phase, confidence, source, notes
// The LAST entry must stay the Custom profile.
const VehicleProfile PROFILES[] = {
  // ---- Generic templates -------------------------------------------------
  {"Generic", "Hall / Hall", "60-2 + 1 cam", T::Hall, T::Hall, 60, 2, 1, 90, 0, 0, C::Template, "-",
   "Digital 3-wire sensor template."},
  {"Generic", "VR / Hall", "60-2 + 1 cam", T::MagneticVR, T::Hall, 60, 2, 1, 90, 0, 0, C::Template, "-",
   "Common mixed sensor template."},
  {"Generic", "VR / VR", "60-2 + 1 cam", T::MagneticVR, T::MagneticVR, 60, 2, 1, 90, 0, 0, C::Template, "-",
   "Two-wire magnetic sensor template."},
  {"Generic", "36-2 + 3 cam", "template", T::MagneticVR, T::Hall, 36, 2, 3, 60, 0, 0, C::Template, "-",
   "Toyota-style layout, equal cam spacing."},
  {"Generic", "36-1 + 1 cam", "template", T::MagneticVR, T::Hall, 36, 1, 1, 90, 0, 0, C::Template, "-",
   "Ford-style layout."},
  {"Generic", "30-2 + 1 cam", "template", T::MagneticVR, T::Hall, 30, 2, 1, 90, 0, 0, C::Template, "-",
   "Generic 30-2 crank wheel."},
  {"Generic", "24-1 + 1 cam", "template", T::Hall, T::Hall, 24, 1, 1, 90, 0, 0, C::Template, "-",
   "Generic 24-1 crank wheel."},
  {"Generic", "12-1 + 1 cam", "template", T::Hall, T::Hall, 12, 1, 1, 90, 0, 0, C::Template, "-",
   "Generic 12-1 crank wheel."},

  // ---- Cross-checked crank pattern + cam pulse count ----------------------
  {"Toyota", "Vios / Yaris / Probox (NCP)", "1NZ-FE", T::MagneticVR, T::MagneticVR, 36, 2, 3, 60, 0, 0, C::Checked,
   HALTECH, "36-2 crank, 3-tooth intake cam (VVT-i). Sensor types are typical, not checked. Cam angles approximate."},
  {"Toyota", "Altis / Camry (ACV)", "2AZ-FE", T::MagneticVR, T::MagneticVR, 36, 2, 3, 60, 0, 0, C::Checked,
   HALTECH, "36-2 crank, 3-tooth intake cam. Sensor types typical. Cam angles approximate."},
  {"Toyota", "Celica / MR-S", "2ZZ-GE", T::MagneticVR, T::MagneticVR, 36, 2, 3, 60, 0, 0, C::Checked,
   HALTECH, "Reference says 36-2 and 3-tooth cam is common to Toyota VVT-i engines."},
  {"Toyota", "Hilux / Hiace (petrol)", "2RZ-FE / 3RZ-FE", T::MagneticVR, T::MagneticVR, 36, 2, 1, 90, 0, 0, C::Partial,
   HALTECH, "36-2 crank checked. Cam shape not found: 1-pulse template."},
  {"General Motors", "LS2 / LS3 V8", "6.0 / 6.2 L", T::MagneticVR, T::Hall, 60, 2, 4, 30, 60, 0, C::Checked,
   HALTECH, "60-2 (58x) crank, 4-tooth cam with 2 small + 2 large. Order/angles approximate."},
  {"VW / Audi", "1.8T 20V", "AWT / APX", T::MagneticVR, T::Hall, 60, 2, 4, 30, 60, 0, C::Checked,
   HALTECH, "60-2 crank, 4-tooth cam with 2 large + 2 small. Order/angles approximate."},
  {"Ford", "Focus / Mondeo (early)", "Zetec-E / Duratec 2.0", T::MagneticVR, T::MagneticVR, 36, 1, 1, 90, 0, 0, C::Checked,
   HALTECH, "36-1 crank, early engines 1-tooth cam."},
  {"Ford", "Focus / Mondeo (VCT)", "Duratec 2.0", T::MagneticVR, T::MagneticVR, 36, 1, 5, 20, 0, 0, C::Checked,
   HALTECH, "36-1 crank, later engines 5-tooth cam. Cam angles approximate."},

  // ---- Previous entries: no trigger data found, generic template only -----
  {"Toyota", "Hilux Vigo", "1KD-FTV (typical)", T::MagneticVR, T::Hall, 60, 2, 1, 90, 0, 0, C::Unverified, "-",
   "No reference found. Output is the 60-2 template: use Custom after checking service data."},
  {"Isuzu", "D-Max", "4JJ1 (typical)", T::MagneticVR, T::Hall, 60, 2, 1, 90, 0, 0, C::Unverified, "-",
   "No reference found. Output is the 60-2 template."},
  {"Honda", "Civic FD", "R18A (reference)", T::Hall, T::Hall, 60, 2, 1, 90, 0, 0, C::Unverified, "-",
   "R18A not checked. Honda K-series is documented as 12+1 (an extra tooth, not a gap), which this generator cannot make yet."},
  {"Nissan", "Navara D40", "YD25 (reference)", T::Hall, T::Hall, 60, 2, 1, 90, 0, 0, C::Unverified, "-",
   "No reference found. Output is the 60-2 template."},
  {"Mitsubishi", "Triton", "4D56 (reference)", T::Hall, T::Hall, 60, 2, 1, 90, 0, 0, C::Unverified, "-",
   "No reference found. Output is the 60-2 template."},

  // ---- Must be last -------------------------------------------------------
  {"Custom", "Your own pattern", "set N-M below", T::MagneticVR, T::Hall, 36, 2, 1, 90, 0, 0, C::Template, "-",
   "Enter N-M and cam pulses, e.g. 60-2, 36-2, 24-1."}
};

String jsonEscape(const char *value) {
  String out;
  while (*value) {
    if (*value == '"' || *value == '\\') out += '\\';
    out += *value++;
  }
  return out;
}
}

size_t VehicleProfiles::count() { return sizeof(PROFILES) / sizeof(PROFILES[0]); }

const VehicleProfile &VehicleProfiles::get(size_t index) {
  if (index >= count()) index = 0;
  return PROFILES[index];
}

bool VehicleProfiles::isCustom(size_t index) { return index + 1 == count(); }

const char *VehicleProfiles::typeName(TriggerSensorType type) {
  return type == TriggerSensorType::Hall ? "Hall effect" : "Magnetic VR";
}

const char *VehicleProfiles::confidenceName(Confidence c) {
  switch (c) {
    case Confidence::Checked: return "checked";
    case Confidence::Partial: return "partial";
    case Confidence::Unverified: return "unverified";
    default: return "template";
  }
}

TriggerTable::Pattern VehicleProfiles::resolve(size_t index, const TriggerTable::Pattern &custom) {
  if (isCustom(index)) return TriggerTable::sanitize(custom);
  const auto &p = get(index);
  TriggerTable::Pattern out;
  out.teeth = p.teeth;
  out.missing = p.missing;
  out.cmpCount = p.cmpCount;
  out.cmpWidth = p.cmpWidth;
  out.cmpWidth2 = p.cmpWidth2;
  out.cmpPhase = p.cmpPhase;
  return TriggerTable::sanitize(out);
}

String VehicleProfiles::toJson() {
  String json = "[";
  for (size_t i = 0; i < count(); ++i) {
    if (i) json += ',';
    const auto &p = PROFILES[i];
    json += "{\"id\":" + String(i);
    json += ",\"brand\":\"" + jsonEscape(p.brand) + "\"";
    json += ",\"model\":\"" + jsonEscape(p.model) + "\"";
    json += ",\"engine\":\"" + jsonEscape(p.engine) + "\"";
    json += ",\"ckpType\":\"" + String(typeName(p.ckpType)) + "\"";
    json += ",\"cmpType\":\"" + String(typeName(p.cmpType)) + "\"";
    json += ",\"ckpPattern\":\"" + String(p.teeth) + "-" + String(p.missing) + "\"";
    json += ",\"teeth\":" + String(p.teeth) + ",\"missing\":" + String(p.missing);
    json += ",\"cmpCount\":" + String(p.cmpCount) + ",\"cmpWidth\":" + String(p.cmpWidth);
    json += ",\"cmpWidth2\":" + String(p.cmpWidth2) + ",\"cmpPhase\":" + String(p.cmpPhase);
    json += ",\"custom\":" + String(isCustom(i) ? "true" : "false");
    json += ",\"confidence\":\"" + String(confidenceName(p.confidence)) + "\"";
    json += ",\"source\":\"" + jsonEscape(p.source) + "\"";
    json += ",\"notes\":\"" + jsonEscape(p.notes) + "\"}";
  }
  return json + "]";
}
