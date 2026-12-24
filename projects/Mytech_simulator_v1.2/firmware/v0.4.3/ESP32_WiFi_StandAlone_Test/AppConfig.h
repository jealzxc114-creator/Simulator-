#pragma once
#include <Arduino.h>

namespace Config {
constexpr char FW_VERSION[] = "1.4.3";
constexpr char AP_SSID[] = "PUK_SIMULATOR_TEST";
constexpr char AP_PASSWORD[] = "12345678";
const IPAddress AP_IP(192, 168, 4, 1);
const IPAddress AP_GATEWAY(192, 168, 4, 1);
const IPAddress AP_MASK(255, 255, 255, 0);

constexpr uint8_t LED_PIN = 2;
constexpr uint8_t SCOPE_PIN = 4;
constexpr uint8_t CKP_PIN = 23;
constexpr uint8_t CMP_PIN = 14;
constexpr uint8_t TPS_PIN = 25;
constexpr uint8_t MAP_PIN = 26;
constexpr uint8_t ECT_PIN = 27;
constexpr uint8_t IAT_PIN = 32;
constexpr uint8_t O2_PIN = 33;
constexpr uint16_t MAX_RPM = 8000;
constexpr uint32_t CRANK_TIMER_HZ = 10000000; // 0.1 us ticks: exact slot periods up to 64 teeth @ 8000 rpm
static_assert(CRANK_TIMER_HZ * 60ULL / (uint64_t(MAX_RPM) * 64 * 2) >= 500, "slot period below 50 us at MAX_RPM");
}

