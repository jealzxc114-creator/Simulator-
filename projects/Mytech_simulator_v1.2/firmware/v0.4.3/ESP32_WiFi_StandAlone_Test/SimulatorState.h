#pragma once
#include <Arduino.h>
#include "AppConfig.h"
#include "TriggerTable.h"

struct SensorValues {
  uint8_t tps = 10, map = 40, ect = 50, iat = 40, o2 = 50;
};

class SimulatorState {
public:
  bool running = false, ckpEnabled = true, cmpEnabled = true;
  bool ledTest = false, scopeTest = false, selfTestActive = false;
  uint16_t rpm = 1000;
  uint8_t vehicleProfile = 0;
  // User-defined pattern, used when the Custom profile (last entry) is selected.
  uint8_t customTeeth = 36, customMissing = 2, customCmpCount = 1;
  uint16_t customCmpWidth = 90;
  uint32_t selfTestSequence = 0; // Loop-task command generation, never read by ISR.
  SensorValues sensors;

  void begin();
  void setSensor(const String &name, int value);
  void startSelfTest();
  TriggerTable::Pattern customPattern() const;
  void sanitizeCustom();
  void updateSelfTest();
  String toJson() const;

private:
  uint32_t selfTestStartedAt = 0;
};

