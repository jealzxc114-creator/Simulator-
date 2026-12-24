#pragma once
#include <Arduino.h>
#include "TriggerTable.h"

enum class TriggerSensorType : uint8_t { Hall, MagneticVR };

// How far the trigger data of a profile has been checked.
//  Template   - generic pattern, not tied to a real engine
//  Checked    - crank N-M and cam pulse COUNT cross-checked against a published
//               tuning reference (see `source`); cam pulse angles/width are approximate
//  Partial    - crank pattern checked, cam is only a template
//  Unverified - no reference found; waveform is only the generic 60-2 template
enum class Confidence : uint8_t { Template, Checked, Partial, Unverified };

struct VehicleProfile {
  const char *brand;
  const char *model;
  const char *engine;
  TriggerSensorType ckpType;
  TriggerSensorType cmpType;
  uint8_t teeth;            // CKP wheel positions N
  uint8_t missing;          // CKP missing teeth M  (pattern "N-M")
  uint8_t cmpCount;         // CMP pulses per 720 degrees
  uint16_t cmpWidth;        // CMP pulse width, crank degrees
  uint16_t cmpWidth2;       // width of every 2nd pulse (0 = same)
  uint16_t cmpPhase;        // start of first pulse, crank degrees after tooth 0
  Confidence confidence;
  const char *source;
  const char *notes;
};

namespace VehicleProfiles {
  size_t count();
  const VehicleProfile &get(size_t index);
  bool isCustom(size_t index);                      // last entry = user-defined pattern
  const char *typeName(TriggerSensorType type);
  const char *confidenceName(Confidence c);
  // Waveform actually generated for a profile (custom profile uses `custom`).
  TriggerTable::Pattern resolve(size_t index, const TriggerTable::Pattern &custom);
  String toJson();
}
