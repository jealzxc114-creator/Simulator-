#pragma once
#include <stdint.h>
#include <string.h>

// Pure C++ (no Arduino / GPIO / timer): builds the per-slot output table that
// the crank timer ISR walks through. Can be unit-tested on a PC.
//
// One engine cycle = 720 crank degrees = 4*teeth half-tooth slots.
//   slot bit0 (1) -> CKP level, bit1 (2) -> CMP level
// CKP: a wheel with `teeth` positions of which the last `missing` are absent.
//      Every present tooth is high for one slot (50 % duty) and low for one.
// CMP: `cmpCount` pulses spread evenly over the 720-degree cycle.
//      Even pulses are `cmpWidth` degrees wide, odd pulses `cmpWidth2`
//      (0 = same as cmpWidth), the first one starts at `cmpPhase` degrees.
namespace TriggerTable {

constexpr uint8_t MinTeeth = 4;
constexpr uint8_t MaxTeeth = 64;      // 4 * 64 = 256 slots = lut size
constexpr uint8_t MaxMissing = 3;
constexpr uint8_t MaxCmpCount = 8;
constexpr uint16_t MaxSlots = 256;

struct Pattern {
  uint8_t teeth = 60;
  uint8_t missing = 2;
  uint8_t cmpCount = 1;
  uint16_t cmpWidth = 90;
  uint16_t cmpWidth2 = 0;
  uint16_t cmpPhase = 0;

  bool operator==(const Pattern &o) const {
    return teeth == o.teeth && missing == o.missing && cmpCount == o.cmpCount &&
           cmpWidth == o.cmpWidth && cmpWidth2 == o.cmpWidth2 && cmpPhase == o.cmpPhase;
  }
  bool operator!=(const Pattern &o) const { return !(*this == o); }
};

// Clamp any input to something buildable. Never fails.
inline Pattern sanitize(Pattern p) {
  if (p.teeth < MinTeeth) p.teeth = MinTeeth;
  if (p.teeth > MaxTeeth) p.teeth = MaxTeeth;
  if (p.missing > MaxMissing) p.missing = MaxMissing;
  if (p.missing > p.teeth - 2) p.missing = p.teeth - 2;   // keep >= 2 teeth per revolution
  if (p.cmpCount > MaxCmpCount) p.cmpCount = MaxCmpCount;
  if (p.cmpCount == 0) { p.cmpWidth = 0; p.cmpWidth2 = 0; p.cmpPhase = 0; return p; }
  const uint16_t pitch = 720 / p.cmpCount;
  const uint16_t maxWidth = p.cmpCount == 1 ? 540 : uint16_t(pitch * 3 / 4);
  if (p.cmpWidth < 1) p.cmpWidth = 1;
  if (p.cmpWidth > maxWidth) p.cmpWidth = maxWidth;
  if (p.cmpWidth2 > maxWidth) p.cmpWidth2 = maxWidth;
  p.cmpPhase %= 720;
  return p;
}

constexpr uint16_t slotCount(const Pattern &p) { return uint16_t(p.teeth) * 4; }

// Writes slotCount(p) bytes into lut (capacity MaxSlots) and returns that count.
inline uint16_t build(Pattern pattern, uint8_t *lut) {
  const Pattern p = sanitize(pattern);
  const uint16_t slots = slotCount(p);
  memset(lut, 0, MaxSlots);
  const uint16_t perRev = uint16_t(p.teeth) * 2;
  for (uint8_t rev = 0; rev < 2; ++rev) {
    for (uint8_t tooth = 0; tooth < p.teeth - p.missing; ++tooth) {
      lut[rev * perRev + tooth * 2] |= 1;
    }
  }
  for (uint8_t k = 0; k < p.cmpCount; ++k) {
    const uint16_t width = (k & 1) && p.cmpWidth2 ? p.cmpWidth2 : p.cmpWidth;
    const uint32_t startDeg = (uint32_t(p.cmpPhase) + uint32_t(k) * 720 / p.cmpCount) % 720;
    uint32_t first = (startDeg * slots + 360) / 720;
    uint32_t last = ((startDeg + width) * slots + 360) / 720;
    if (last <= first) last = first + 1;                    // at least one slot
    for (uint32_t s = first; s < last; ++s) lut[s % slots] |= 2;
  }
  return slots;
}

// Timer ticks per half-tooth slot. timerHz is the crank timer frequency.
// One revolution has 2*teeth slots, so ticks = timerHz*60 / (rpm*2*teeth).
inline uint32_t slotTicks(uint32_t timerHz, uint16_t rpm, uint8_t teeth) {
  const uint64_t denom = uint64_t(rpm) * teeth * 2;
  if (denom == 0) return 0;
  return uint32_t((uint64_t(timerHz) * 60 + denom / 2) / denom);
}

}  // namespace TriggerTable
