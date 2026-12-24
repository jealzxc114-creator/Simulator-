#include "SignalGenerator.h"
#include "AppConfig.h"
#include "VehicleProfiles.h"
#include "soc/gpio_struct.h"

#if !defined(CONFIG_IDF_TARGET_ESP32)
#error "This development candidate targets classic ESP32 only; verify the actual chip first."
#endif

namespace {
constexpr uint32_t ckpMask = 1UL << Config::CKP_PIN;
constexpr uint32_t cmpMask = 1UL << Config::CMP_PIN;
constexpr uint32_t scopeMask = 1UL << Config::SCOPE_PIN;
static_assert(Config::CKP_PIN < 32 && Config::CMP_PIN < 32 && Config::SCOPE_PIN < 32,
              "Direct GPIO register masks require pins below 32");
}

void IRAM_ATTR SignalGenerator::crankInterrupt(void *arg) {
  auto *self = static_cast<SignalGenerator *>(arg);
  portENTER_CRITICAL_ISR(&self->mux);
  uint32_t high = 0;
  if (self->active) {
    // One slot = half a tooth. The table holds 4*teeth slots per 720 degrees.
    const uint16_t slot = self->edge;
    const uint8_t level = self->slotTable[slot];
    if (self->ckpEnabled && (level & 1)) high |= ckpMask;
    if (self->cmpEnabled && (level & 2)) high |= cmpMask;
    const uint16_t next = slot + 1;
    self->edge = next >= self->slotTotal ? 0 : next;
  }
  GPIO.out_w1tc = (ckpMask | cmpMask) & ~high;
  GPIO.out_w1ts = high;
  portEXIT_CRITICAL_ISR(&self->mux);
}

void IRAM_ATTR SignalGenerator::scopeInterrupt(void *arg) {
  auto *self = static_cast<SignalGenerator *>(arg);
  portENTER_CRITICAL_ISR(&self->mux);
  const bool enabled = self->scopeEnabled || (self->selfTestScope && self->selfTestTicks > 0);
  if (self->selfTestTicks > 0) --self->selfTestTicks;
  self->scopeLevel = enabled ? !self->scopeLevel : false;
  if (self->scopeLevel) GPIO.out_w1ts = scopeMask;
  else GPIO.out_w1tc = scopeMask;
  portEXIT_CRITICAL_ISR(&self->mux);
}

void SignalGenerator::begin() {
  for (uint8_t pin : {Config::CKP_PIN, Config::CMP_PIN, Config::SCOPE_PIN}) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  crankTimer = timerBegin(Config::CRANK_TIMER_HZ);
  scopeTimer = timerBegin(1000000);
  if (!crankTimer || !scopeTimer) {
    if (crankTimer) timerEnd(crankTimer);
    if (scopeTimer) timerEnd(scopeTimer);
    crankTimer = scopeTimer = nullptr;
    state.running = false;
    Serial.println("Hardware timer allocation failed; waveform outputs disabled.");
    return;
  }
  timerStop(crankTimer);
  timerAttachInterruptArg(crankTimer, crankInterrupt, this);
  timerAttachInterruptArg(scopeTimer, scopeInterrupt, this);
  timerAlarm(scopeTimer, 500, true, 0); // 500 us half-period = 1 kHz.
}

void SignalGenerator::update() {
  if (!crankTimer || !scopeTimer) {
    state.running = false;
    return;
  }
  const bool run = state.running && state.rpm > 0;
  // Waveform shape of the selected vehicle profile (or the Custom pattern).
  const TriggerTable::Pattern pattern = VehicleProfiles::resolve(state.vehicleProfile, state.customPattern());
  const bool patternChanged = !patternApplied || pattern != appliedPattern;
  const bool reconfigure = patternChanged || run != appliedRunning || (run && state.rpm != appliedRpm);
  if (reconfigure) {
    uint8_t newTable[TriggerTable::MaxSlots];
    uint16_t newTotal = slotTotal;
    if (patternChanged) newTotal = TriggerTable::build(pattern, newTable);
    // Disarm under the same lock as ISR GPIO writes, so STOP cannot race an edge.
    portENTER_CRITICAL(&mux);
    active = false;
    edge = 0;
    GPIO.out_w1tc = ckpMask | cmpMask;
    if (patternChanged) {
      memcpy(slotTable, newTable, sizeof(slotTable));
      slotTotal = newTotal;
    }
    portEXIT_CRITICAL(&mux);
    timerStop(crankTimer);
    if (run) {
      const uint32_t ticks = TriggerTable::slotTicks(Config::CRANK_TIMER_HZ, state.rpm, pattern.teeth);
      timerWrite(crankTimer, 0);
      timerAlarm(crankTimer, ticks, true, 0);
    }
    appliedPattern = pattern;
    patternApplied = true;
  }
  portENTER_CRITICAL(&mux);
  ckpEnabled = state.ckpEnabled;
  cmpEnabled = state.cmpEnabled;
  active = run;
  if (!run || !ckpEnabled) GPIO.out_w1tc = ckpMask;
  if (!run || !cmpEnabled) GPIO.out_w1tc = cmpMask;
  // Manual scope test and timed self-test are independent of START/STOP.
  scopeEnabled = state.scopeTest && !state.selfTestActive;
  selfTestScope = state.selfTestActive;
  if (state.selfTestActive && (!appliedSelfTest || state.selfTestSequence != appliedSelfTestSequence)) {
    selfTestTicks = 6000;
    scopeLevel = false;
    GPIO.out_w1tc = scopeMask;
  }
  if (!state.selfTestActive) selfTestTicks = 0;
  if (!scopeEnabled && !selfTestScope) {
    scopeLevel = false;
    GPIO.out_w1tc = scopeMask;
  }
  portEXIT_CRITICAL(&mux);
  if (reconfigure && run) timerStart(crankTimer);
  appliedRunning = run;
  appliedRpm = state.rpm;
  appliedSelfTest = state.selfTestActive;
  appliedSelfTestSequence = state.selfTestSequence;
  if (!state.selfTestActive) digitalWrite(Config::LED_PIN, state.ledTest);
}

