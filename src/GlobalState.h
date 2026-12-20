#ifndef GLOBAL_STATE_H
#define GLOBAL_STATE_H

#include <Arduino.h>
#include "PinConfig.h"   // RELAY_CHANNEL_PINS — flex channels are looked up by channel, not by GPIO

/**
 * @file GlobalState.h
 * @brief Centralized global state management with organized data structures
 * 
 * Organizes all global variables into semantic groups to improve code clarity,
 * maintainability, and reduce the cognitive load of tracking scattered state.
 */

// ============================================================================
// WIFI & NETWORK CONFIGURATION
// ============================================================================

struct WifiConfig {
  String ssid = "";
  String wifiPassword = "";
  String switchStr = "";
  static constexpr const char* lightningPrefix = "lightning:";
};

extern WifiConfig wifiConfig;

// ============================================================================
// DISPLAY & THEME SETTINGS
// ============================================================================

struct DisplayConfig {
  String orientation = "h";  // "h" for horizontal, "v" for vertical
  String theme = "black-white";
};

extern DisplayConfig displayConfig;

// ============================================================================
// LIGHTNING PAYMENT CONFIGURATION
// ============================================================================

struct LightningConfig {
  char lightning[640] = "";     // Main Lightning URL/QR code (BOLT11 invoices with route hints can exceed 400 chars)
  String thresholdKey = "";     // Optional threshold mode key
  String thresholdAmount = "";  // Threshold amount in sats
  String thresholdPin = "";     // GPIO pin for threshold
  String thresholdTime = "";    // Threshold timeout
  String thresholdLnurl = "";   // Alternative LNURL for threshold mode
};

extern LightningConfig lightningConfig;

// ============================================================================
// POWER MANAGEMENT & SCREENSAVER
// ============================================================================

struct PowerConfig {
  String screensaver = "off";   // Screensaver mode: "off", "on", etc.
  String deepSleep = "off";     // Deep sleep mode: "off", "freeze", "light"
  String activationTime = "5";  // Screensaver activation time in minutes
  unsigned long activationTimeoutMs = 0;  // Screensaver timeout in milliseconds
  String deepSleepTime = "30";  // Deep sleep activation time in minutes
  unsigned long deepSleepTimeoutMs = 0;   // Deep sleep timeout in milliseconds
  unsigned long lastWakeUpTime = 0;  // Track when device woke up from screensaver
};

extern PowerConfig powerConfig;

// ============================================================================
// EXTERNAL LED BUTTON STATE & CONFIGURATION
// ============================================================================

struct ExternalButtonState {
  bool pressed = false;
  bool holdActionFired = false;
  uint8_t clickCount = 0;
  unsigned long sequenceStart = 0;
  unsigned long pressStartTime = 0;
  unsigned long lastChange = 0;
  bool enabled = false; // Whether external button is enabled (replaces onboard buttons)
};

struct ExternalButtonConfig {
  static constexpr unsigned long DEBOUNCE_MS = 50;
  static constexpr unsigned long TRIPLE_WINDOW_MS = 2000;
  static constexpr unsigned long HELP_HOLD_MS = 2000;
  static constexpr unsigned long CONFIG_HOLD_MS = 3000;
  static constexpr unsigned long CONFIG_EXIT_GUARD_MS = 2000; // Minimum time before button/touch can exit config
};

extern ExternalButtonState externalButtonState;

// ============================================================================
// SPECIAL MODES & WAVEFORM CONTROL
// ============================================================================

struct SpecialModeConfig {
  String mode = "standard";  // "standard", "frequency", "brightness", etc.
  float frequency = 1.0;     // Frequency multiplier for waveform mode
  float dutyCycleRatio = 1.0; // Duty cycle for PWM modes
};

extern SpecialModeConfig specialModeConfig;

// ============================================================================
// MULTI-CHANNEL CONTROL & BTC TICKER
// ============================================================================

struct MultiChannelConfig {
  String mode = "off";        // "off", "duo", "quattro", "servo"
  String btcTickerMode = "off"; // "off", "always", "selecting"
  volatile bool btcTickerActive = false; // volatile for multi-threaded WebSocket access
  volatile int currentProduct = -1;    // -1 = selection screen, 1-4 = product number (volatile for multi-context access)
};

extern MultiChannelConfig multiChannelConfig;

// ============================================================================
// VENDING MACHINE SENSOR INPUTS
// T-Display-S3: Single sensor on GPIO 2
// ESP32 Dev Headless: Two sensors on GPIO 22 and GPIO 23
// ============================================================================

struct LightBarrierConfig {
  // Sensor 1 — GPIO 2 (T-Display-S3) or GPIO 22 (headless)
  String mode = "no";  // "no" (disabled), "yes" (stop action on trigger), "monitor" (block next payment), "level" (level monitoring), "relay" (relay output synced with pin 12)
  bool enabled = false;         // true when mode == "yes"
  bool monitoring = false;      // true when mode == "monitor"
  bool levelMonitoring = false; // true when mode == "level"
  bool relayOutput = false;     // true when mode == "relay" (headless: GPIO acts as relay output, synced with pin 12)
  bool blocked = false;         // runtime: product output currently blocked (monitor mode)
  bool binEmpty = false;        // runtime: supply bin is empty (level monitoring mode)
  unsigned long minActionTime = 2000; // Minimum 2 seconds before light barrier can stop action

  // Sensor 2 — GPIO 23 (headless only)
  String mode2 = "no";
  bool enabled2 = false;
  bool monitoring2 = false;
  bool levelMonitoring2 = false;
  bool relayOutput2 = false;    // true when mode2 == "relay"
  bool blocked2 = false;
  bool binEmpty2 = false;

  // Sensor 3 — JC3248W535C only (GPIO 6 / CH05). The Touch 3.5 exposes all three
  // ADC1-capable pins (GPIO 5/6/7) as sensor-capable channels; this is the third.
  String mode3 = "no";
  bool enabled3 = false;
  bool monitoring3 = false;
  bool levelMonitoring3 = false;
  bool relayOutput3 = false;    // true when mode3 == "relay"
  bool blocked3 = false;
  bool binEmpty3 = false;

  bool isActive() const { return enabled || monitoring || levelMonitoring; }
  bool isActive2() const { return enabled2 || monitoring2 || levelMonitoring2; }
  bool isActive3() const { return enabled3 || monitoring3 || levelMonitoring3; }
  bool isAnyActive() const { return isActive() || isActive2() || isActive3(); }
  // True when any sensor condition blocks payments
  bool isAnyBlocking() const { return blocked || blocked2 || blocked3 || binEmpty || binEmpty2 || binEmpty3; }
};

extern LightBarrierConfig lightBarrierConfig;

// ============================================================================
// SERVO MOTOR CONFIGURATION (Servo multi-channel mode)
// ============================================================================

struct ServoConfig {
  // Servo 1 — positional 0-180° on Pin 13 (independent channel)
  int servo1Start = 0;       // Start angle 0-180° (rest position)
  int servo1End = 0;         // End angle 0-180° (active position)
  int servo1Duration = 0;    // Sweep duration ms (0 = max speed)
  // Servo 2 — continuous rotation (360°/multiturn) on Pin 10 (independent channel)
  int servo2Speed = 0;       // Speed value 0-180 (90=stop, <90=CCW, >90=CW)
  int servo2Duration = 0;    // Spin duration ms
  // Relay activation in servo mode
  String relayMode = "one-for-all"; // "one-for-all" (default), "relay1", "both", "off"
  // Pin 13 / Pin 10 configured as external relay (not servo) in servo mode
  bool pin13IsRelay = false;
  bool pin10IsRelay = false;
  // 180° servos (all boards): false = keep holding the start position,
  // true = switch the control signal off at standstill ("servoStandstill")
  bool releaseAtStandstill = false;
  // Helper: channel is active if servo params are non-zero OR pin is in relay mode
  bool servo1Active() const { return servo1Start != 0 || servo1End != 0 || pin13IsRelay; }
  bool servo2Active() const { return (servo2Speed != 0 && servo2Speed != 90) || pin10IsRelay; }
  bool relay1Active() const { return relayMode != "off"; }
  bool relay2Active() const { return relayMode == "both"; }
  // One For All mode: Pin 12 triggers all channels simultaneously
  bool oneForAll() const { return relayMode == "one-for-all"; }
  // Count active channels in servo mode
  // In One For All mode always 1 (only Pin 12 QR is shown)
  int activeChannelCount() const {
    if (oneForAll()) return 1;
    int count = 0;
    if (relay1Active()) count++;
    if (servo1Active()) count++;
    if (servo2Active()) count++;
    if (relay2Active()) count++;
    return count;
  }
  // Map product number (1-based) to pin, skipping inactive channels
  // In One For All mode always returns Pin 12
  int productToPin(int product) const {
    if (oneForAll()) return 12;
    const int pins[] = {12, 13, 10, 11};
    const bool active[] = {relay1Active(), servo1Active(), servo2Active(), relay2Active()};
    int count = 0;
    for (int i = 0; i < 4; i++) {
      if (active[i]) {
        count++;
        if (count == product) return pins[i];
      }
    }
    return 12; // fallback
  }
};

extern ServoConfig servoConfig;

// ============================================================================
// CHANNEL 4 AMBIENT LIGHT (GPIO 11 on T-Display-S3 only)
// ============================================================================

struct Channel4AmbientConfig {
  String mode = "normal";    // "normal" (default 4-channel behavior), "ambient" (backlight sync)
  bool enabled = false;      // Parsed boolean: true if ambient mode is active
};

extern Channel4AmbientConfig channel4AmbientConfig;

// ============================================================================
// C3 FLEX CHANNEL CONFIGURATION (ESP32-C3-21-1 only)
// GPIO6 (PIN_FLEX_CH01) and GPIO7 (PIN_FLEX_CH02) can each be independently
// configured as secondary actuator or sensor inputs.
//   relay    — secondary relay output, fires together with GPIO4
//   servo180 — 180° positional servo (0°–180°)
//   servo360 — 360° continuous servo (speed + duration)
//   yes      — sensor: stop relay action when triggered (INPUT_PULLUP, active LOW)
//   monitor  — sensor: block next payment until path is cleared
//   level    — sensor: block payments when bin is empty (HIGH = empty / no product)
// ============================================================================
#ifdef BOARD_ESP32C3_21_1
struct C3FlexChannelConfig {
  // ── GPIO6 (flex channel 1) ──────────────────────────────────────────
  String gpio6Mode = "no";
  bool gpio6Relay        = false;
  bool gpio6Servo180     = false;
  bool gpio6Servo360     = false;
  bool gpio6SensorStop   = false;   // mode == "yes"
  bool gpio6SensorMonitor = false;  // mode == "monitor"
  bool gpio6SensorLevel  = false;   // mode == "level"
  // Servo params — GPIO6 as 180° servo
  int gpio6S180Start    = 0;
  int gpio6S180End      = 0;
  int gpio6S180Duration = 0;
  // Servo params — GPIO6 as 360° servo
  int gpio6S360Speed    = 0;
  int gpio6S360Duration = 0;
  // Runtime sensor state — GPIO6
  bool gpio6Blocked  = false;   // monitor mode: product blocking output
  bool gpio6BinEmpty = false;   // level mode: supply bin empty

  // ── GPIO7 (flex channel 2) ──────────────────────────────────────────
  String gpio7Mode = "no";
  bool gpio7Relay        = false;
  bool gpio7Servo180     = false;
  bool gpio7Servo360     = false;
  bool gpio7SensorStop   = false;
  bool gpio7SensorMonitor = false;
  bool gpio7SensorLevel  = false;
  int gpio7S180Start    = 0;
  int gpio7S180End      = 0;
  int gpio7S180Duration = 0;
  int gpio7S360Speed    = 0;
  int gpio7S360Duration = 0;
  bool gpio7Blocked  = false;
  bool gpio7BinEmpty = false;

  // ── Helpers ─────────────────────────────────────────────────────────
  bool isAnyBlocking() const { return gpio6Blocked || gpio6BinEmpty || gpio7Blocked || gpio7BinEmpty; }
  bool isAnySensor()   const { return gpio6SensorStop || gpio6SensorMonitor || gpio6SensorLevel ||
                                      gpio7SensorStop || gpio7SensorMonitor || gpio7SensorLevel; }
  bool isAnyActor()    const { return gpio6Relay || gpio6Servo180 || gpio6Servo360 ||
                                      gpio7Relay || gpio7Servo180 || gpio7Servo360; }
};
extern C3FlexChannelConfig c3FlexConfig;
#endif  // BOARD_ESP32C3_21_1

// ============================================================================
// TOUCH 3.5 FLEX CHANNEL CONFIGURATION (JC3248W535C only)
// CH02–CH06 (GPIO 15, 16, 5, 6, 7) can each be independently configured:
//   relay / servo180 / servo360  → payment actor (relay HIGH on payment)
//   ambient-light               → mirrors display backlight state
//   sensor-stop / -monitor / -level → sensor input (INPUT_PULLUP)
//   off                         → not used
// ============================================================================
#ifdef BOARD_JC3248W535C
struct T35AmbientConfig {
  // Channel slots are indexed by CHANNEL, never by GPIO number: the GPIO behind
  // each channel is RELAY_CHANNEL_PINS[i] (PinConfig.h). CH01 is the always-on
  // primary channel, so only CH02..CH06 carry per-channel flags — those are the
  // FLEX_COUNT entries below, in channel order (flex[0] = CH02 … flex[4] = CH06).
  static const int FLEX_COUNT = RELAY_CHANNEL_MAX - 1;   // 5

  // Ambient-light flags (backlight sync)
  bool flexAmbient[FLEX_COUNT] = {false, false, false, false, false};
  bool anyEnabled() const {
    for (int i = 0; i < FLEX_COUNT; i++) if (flexAmbient[i]) return true;
    return false;
  }

  // Relay/servo actor flags (used for OFA: fire together with CH01)
  bool flexActor[FLEX_COUNT] = {false, false, false, false, false};
  bool anyActor() const {
    for (int i = 0; i < FLEX_COUNT; i++) if (flexActor[i]) return true;
    return false;
  }
  // Highest 1-based product position that is a payment channel (CH01 = 1).
  // Differs from paymentChannelCount when channels have gaps (e.g. CH04 off, CH06 relay).
  int highestPaymentPosition() const {
    for (int i = FLEX_COUNT - 1; i >= 0; i--) if (flexActor[i]) return i + 2;
    return 1;
  }

  // Activation mode
  bool oneForAll = false;      // true: CH01 payment fires all actor channels simultaneously

  // Numerical product selection: customer picks a product by typing its GPIO
  // number on a touch keypad (mutually exclusive with oneForAll)
  bool numericSelect = false;
  // Installer setting as configured (survives mode selection). numericSelect is
  // derived from it and stays false in modes with a single product.
  bool numericSelectConfigured = false;

  // "Display standard output" = no: CH01 (GPIO14) is skipped when browsing products in
  // Multi-channel mode. It stays payable via LNbits / the numeric keypad.
  bool hideStdOutput = false;

  // Derived: total number of independent payment channels (CH01 + relay/servo CH02-CH06)
  int paymentChannelCount = 1;

  // Derived: CH04 (GPIO 5) is set to "battery", so the voltage divider on that
  // pin is measured. Every other CH04 mode leaves the gauge off — see Battery.cpp.
  bool batteryEnabled = false;

  // ── Per-channel servo configuration ──────────────────────────────────
  // A channel set to "servo180"/"servo360" drives a servo (with these
  // parameters) instead of a relay when paid. Array index 0..5 = CH01..CH06,
  // i.e. the same order as RELAY_CHANNEL_PINS.
  struct ServoChannel {
    bool servo180 = false;     // mode == "servo180" (positional 0-180°)
    bool servo360 = false;     // mode == "servo360" (continuous rotation)
    int  s180Start    = 0;     // 180°: start angle (rest position)
    int  s180End      = 0;     // 180°: end angle (active position)
    int  s180Duration = 0;     // 180°: sweep duration ms (0 = max speed)
    int  s360Speed    = 0;     // 360°: speed 0-180 (90 = stop, <90 CCW, >90 CW)
    int  s360Duration = 0;     // 360°: spin duration ms (0 = until action ends)
    bool isServo() const { return servo180 || servo360; }
  };
  ServoChannel servo[RELAY_CHANNEL_MAX];

  // Map a GPIO to its channel index (0..5 = CH01..CH06), or -1 if it is not a
  // payment channel GPIO at all.
  int channelIndexForGpio(int gpio) const {
    for (int i = 0; i < RELAY_CHANNEL_MAX; i++) {
      if (RELAY_CHANNEL_PINS[i] == gpio) return i;
    }
    return -1;
  }
  // Map a GPIO to its flex slot (0..4 = CH02..CH06), or -1 for CH01 / unknown.
  int flexIndexForGpio(int gpio) const {
    int ch = channelIndexForGpio(gpio);
    return (ch >= 1) ? ch - 1 : -1;
  }
  bool ambientForGpio(int gpio) const {
    int i = flexIndexForGpio(gpio);
    return i >= 0 && flexAmbient[i];
  }
  bool actorForGpio(int gpio) const {
    int i = flexIndexForGpio(gpio);
    return i >= 0 && flexActor[i];
  }

  int servoIndexForGpio(int gpio) const { return channelIndexForGpio(gpio); }
  bool isServoGpio(int gpio) const {
    int i = servoIndexForGpio(gpio);
    return i >= 0 && servo[i].isServo();
  }
};
extern T35AmbientConfig t35AmbientConfig;
#endif  // BOARD_JC3248W535C

// ============================================================================
// EXTENSION / API PATH CONFIGURATION
// ============================================================================

// Which LNbits extension the device talks to. Decided once from the device
// string (main.cpp readFiles()):
//   wss://<host>/api/v1/ws/<id>?token=<token>  -> ZAPBOX        (/zapbox/api/v1/...)
//   wss://<host>/api/v1/ws/<id>                -> BITCOINSWITCH (/bitcoinswitch/api/v1/...)
// zapbox_extension v2.7.0+ always hands out a token, bitcoinswitch never does.
// With bitcoinswitch only paid relay triggers work: no NFC payment, PIN pad,
// Ring-Login/teach, Authy, Mini-PoS, device channel or signed triggers.
enum class ExtensionMode { ZAPBOX, BITCOINSWITCH };

struct ExtensionConfig {
  ExtensionMode mode = ExtensionMode::ZAPBOX;
  bool isZapbox() const { return mode == ExtensionMode::ZAPBOX; }
  const char *apiPath() const { return isZapbox() ? "zapbox" : "bitcoinswitch"; }
  // One-time notice for the main loop (e.g. "Authy: needs zapbox extension").
  // Set during config/boot, shown once the screen is free, then cleared.
  char modeNotice[64] = "";
  unsigned long modeNoticeAt = 0;

  // NFC state – written by the NFC task (Core 0), read by loop() (Core 1).
  // Must be volatile to prevent the compiler from caching stale values in registers.
  volatile bool nfcPaymentPending = false;           // True while waiting for LNURLW invoice settlement
  volatile unsigned long nfcPaymentPendingStart = 0; // Timestamp when NFC payment was initiated (for timeout)
  volatile bool nfcPaymentFailed = false;            // True when HTTP POST to server failed – triggers NO LUCK screen
  volatile bool nfcExtensionMismatch = false;        // True when a Bolt Card was tapped in bitcoinswitch mode – main loop shows "NFC not supported"
  volatile bool deviceTokenRejected = false;         // True when the server rejected the device token (extension v2.7.0+) – main loop shows a notice once
  unsigned long deviceTokenRejectedAt = 0;           // Timestamp of the rejection (the notice is dropped if the screen stays busy)
  char nfcErrorDetail[128] = "";                     // Detail message from last NFC HTTP error (shown after NO LUCK screen)
  // Bumped whenever the client gives up on the current tap (60s pending timeout,
  // PIN cancel, ...). The blocking HTTP POST in nfcLnurlwReceived() captures the
  // id when it starts; if it's still running minutes later (stuck on a dead TLS
  // connection) and the id no longer matches, its result is stale and must not
  // reopen the NO LUCK flow for a tap the user already saw fail/time out.
  volatile uint32_t nfcRequestId = 0;
};

extern ExtensionConfig extensionConfig;

// ============================================================================
// BITCOIN DATA & TICKER
// ============================================================================

struct BitcoinData {
  String price = "Loading...";      // Current BTC price
  String blockHigh = "...";          // Block height or other metric
  unsigned long lastUpdate = 0;      // Last update timestamp
};

extern BitcoinData bitcoinData;

// ============================================================================
// MULTI-PRODUCT LABELS
// ============================================================================

// Number of product label slots. 46 covers the largest layout
// (JC3248W535C: 6 GPIO channels + 8 PCF8574 + 16 PCF8575 + 16 MCP23017 virtual pins).
constexpr int PRODUCT_LABELS_MAX = 46;

struct ProductLabels {
  // Labels stored in array by RELAY_CHANNEL_PINS order (see PinConfig.h):
  //   index 0=GPIO12(CH01), 1=GPIO13(CH02)
  //   index 2=CH03 (GPIO10 on T-Display-S3 / GPIO14 on esp32dev)
  //   index 3=CH04 (GPIO11 on T-Display-S3 / GPIO16 on esp32dev)
  //   index 4=GPIO19(CH05), 5=GPIO22(CH06), 6=GPIO23(CH07), 7=GPIO25(CH08)
  //   index 8=GPIO26(CH09), 9=GPIO27(CH10), 10=GPIO32(CH11), 11=GPIO33(CH12)
  //   indices 4-11 only on esp32dev
  // JC3248W535C: index 0-5=GPIO 14/15/16/5/6/7 (CH01-CH06),
  //   index 6-13=PCF8574 virtual pins 200-207
  //   index 14-29=PCF8575 virtual pins 300-315
  //   index 30-45=MCP23017 virtual pins 400-415
  String labels[PRODUCT_LABELS_MAX];
  int durations[PRODUCT_LABELS_MAX] = {0}; // Action time per pin in ms (0 = not configured)
  unsigned long lastUpdate = 0;
};

extern ProductLabels productLabels;

// Helper function to convert GPIO pin to ProductLabels array index.
// Order matches RELAY_CHANNEL_PINS in PinConfig.h.
// CH03/CH04 GPIOs differ per board (see PinConfig.h for details).
//   GPIO 12 → 0 (CH01)   GPIO 13 → 1 (CH02)
//   T-Display-S3: GPIO 10 → 2 (CH03), GPIO 11 → 3 (CH04)
//   esp32dev:     GPIO 14 → 2 (CH03), GPIO 16 → 3 (CH04)
//   GPIO 19 → 4 (CH05)   GPIO 22 → 5 (CH06)
//   GPIO 23 → 6 (CH07)   GPIO 25 → 7 (CH08)
//   GPIO 26 → 8 (CH09)   GPIO 27 → 9 (CH10)
//   GPIO 32 → 10 (CH11)  GPIO 33 → 11 (CH12)  ← esp32dev only
// JC3248W535C additionally maps the virtual expander pins:
//   200-207 → 6-13   (PCF8574 P0-P7)
//   300-315 → 14-29  (PCF8575 P00-P07 / P10-P17)
// Returns -1 if pin is not a relay channel.
inline int getPinIndex(int pin) {
  switch (pin) {
#ifdef BOARD_ESP32C3_21_1
    case 4:  return 0;  // ESP32-C3-21-1: GPIO4 = primary relay (CH01)
#endif
#ifdef BOARD_JC3248W535C
    case 14: return 0;  // CH01
    case 15: return 1;  // CH02
    case 16: return 2;  // CH03
    case 5:  return 3;  // CH04
    case 6:  return 4;  // CH05
    case 7:  return 5;  // CH06
    // Virtual IOExpander pins (PCF8574 P0–P7) get their own slots 6–13 —
    // indices 0..5 are taken by GPIO 14/15/16/5/6/7 on this board.
    case 200: return 6;
    case 201: return 7;
    case 202: return 8;
    case 203: return 9;
    case 204: return 10;
    case 205: return 11;
    case 206: return 12;
    case 207: return 13;
    // Virtual IOExpander16 pins (PCF8575 P00–P07 / P10–P17) → slots 14–29
    case 300: return 14;
    case 301: return 15;
    case 302: return 16;
    case 303: return 17;
    case 304: return 18;
    case 305: return 19;
    case 306: return 20;
    case 307: return 21;
    case 308: return 22;
    case 309: return 23;
    case 310: return 24;
    case 311: return 25;
    case 312: return 26;
    case 313: return 27;
    case 314: return 28;
    case 315: return 29;
    // Virtual MCP23017 pins (PA0-PA7 / PB0-PB7) → slots 30-45
    case 400: return 30;
    case 401: return 31;
    case 402: return 32;
    case 403: return 33;
    case 404: return 34;
    case 405: return 35;
    case 406: return 36;
    case 407: return 37;
    case 408: return 38;
    case 409: return 39;
    case 410: return 40;
    case 411: return 41;
    case 412: return 42;
    case 413: return 43;
    case 414: return 44;
    case 415: return 45;
#endif
    case 12: return 0;
    case 13: return 1;
#if ENABLE_DISPLAY
    case 10: return 2;  // CH03 on T-Display-S3 (ESP32-S3)
    case 11: return 3;  // CH04 on T-Display-S3 (ESP32-S3)
#else
    case 14: return 2;  // CH03 on esp32dev (GPIO10/11 = internal flash!)
    case 16: return 3;  // CH04 on esp32dev
#endif
    case 19: return 4;
    case 22: return 5;
    case 23: return 6;
    case 25: return 7;
    case 26: return 8;
    case 27: return 9;
    case 32: return 10;
    case 33: return 11;
#ifndef BOARD_JC3248W535C
    // Virtual IOExpander pins (PCF8574 P0–P7) reuse indices 4–11 on T-Display-S3
    // (GPIO 19/22/23/25/26/27/32/33 are unused on T-Display-S3)
    case 200: return 4;
    case 201: return 5;
    case 202: return 6;
    case 203: return 7;
    case 204: return 8;
    case 205: return 9;
    case 206: return 10;
    case 207: return 11;
#endif
    default: return -1;
  }
}

// ============================================================================
// NETWORK ERROR TRACKING & STATUS
// ============================================================================

struct NetworkStatus {
  struct ErrorCounts {
    uint8_t wifi = 0;
    uint8_t internet = 0;
    uint8_t server = 0;
    uint8_t websocket = 0;
  } errors;

  struct Confirmation {
    bool wifi = false;
    bool internet = false;
    bool server = false;
    bool websocket = false;
  } confirmed;

  unsigned long lastPingTime = 0;
  unsigned long lastPongTime = 0;
  unsigned long lastServerPingTime = 0; // set when server sends WStype_PING to us
  unsigned long wsConnectedTime    = 0; // set when WebSocket TCP connection is established
  bool waitingForPong = false;
};

extern NetworkStatus networkStatus;

// ============================================================================
// TOUCH INPUT STATE
// ============================================================================

struct TouchState {
  bool available = false;
  bool pressed = false;
  unsigned long lastTime = 0;
  unsigned long pressStartTime = 0;
  uint8_t clickCount = 0;
};

extern TouchState touchState;

// ============================================================================
// PRODUCT SELECTION & TIMEOUT TRACKING
// ============================================================================

struct ProductSelectionState {
  unsigned long showTime = 0;  // Timestamp when product selection started
};

extern ProductSelectionState productSelectionState;

// ============================================================================
// PAYMENT QUEUE
// ============================================================================

#include <queue>

struct PaymentQueueItem {
  String payload;           // Payment payload (e.g., "12-5000" or JSON)
  unsigned long timestamp;  // When this payment was received
};

struct PaymentQueue {
  std::queue<PaymentQueueItem> queue;  // Queue of pending payments
  bool processing = false;              // Flag to indicate payment is being processed
  
  // Add a payment to the queue
  void enqueue(const String& payload) {
    PaymentQueueItem item;
    item.payload = payload;
    item.timestamp = millis();
    queue.push(item);
    Serial.printf("[QUEUE] Payment enqueued. Queue size: %d\n", queue.size());
  }
  
  // Get next payment from queue (returns empty string if queue is empty)
  String dequeue() {
    if (queue.empty()) {
      return "";
    }
    PaymentQueueItem item = queue.front();
    queue.pop();
    Serial.printf("[QUEUE] Payment dequeued. Queue size: %d\n", queue.size());
    return item.payload;
  }
  
  // Check if queue has pending payments
  bool hasPending() const {
    return !queue.empty();
  }
  
  // Get current queue size
  size_t size() const {
    return queue.size();
  }
};

extern PaymentQueue paymentQueue;

// ============================================================================
// I/O EXPANDER CONFIGURATION (PCF8574 / PCF8575)
// ============================================================================

struct IOExpanderChannelConfig {
  String mode = "off";   // "off" | "relay"
};

struct IOExpanderConfig {
  bool enabled = false;                   // True when PCF8574 is present and configured
  // Relay trigger polarity. false = active-LOW (default, low-level trigger boards:
  // LOW switches the relay on, all ports start HIGH). true = active-HIGH (high-level
  // trigger boards: HIGH switches on, all ports start LOW). Active-HIGH also avoids
  // the brief relay flicker on power-up, because an I2C glitch before initIOExpander()
  // pulls the ports LOW — harmless when LOW means "off".
  bool activeHigh = false;
  IOExpanderChannelConfig channels[8];    // virtual pins 200–207 → P0–P7
};

extern IOExpanderConfig ioExpanderConfig;

// PCF8575 — 16 relay channels on virtual pins 300–315 (P00–P07 / P10–P17).
// I2C address 0x21 (7-bit) = 0x42 in 8-bit notation: A0 to VDD, A1/A2 to GND.
// 0x20 is deliberately avoided — that is the PCF8574's address and both chip
// families share the 0x20–0x27 range.
struct IOExpander16Config {
  bool enabled = false;
  bool activeHigh = false;    // see IOExpanderConfig::activeHigh
  uint8_t address = 0x21;     // 7-bit I2C address
};

extern IOExpander16Config ioExpander16Config;

// MCP23017 — 16 relay channels on virtual pins 400–415 (PA0–PA7 / PB0–PB7,
// called GPA0–GPB7 in the datasheet).
// I2C address 0x22 (7-bit) = 0x44 in 8-bit notation: A1 to VDD, A0/A2 to GND.
// The MCP23017 shares the 0x20–0x27 range with both PCF chip families, and 0x24
// belongs to the PN532 NFC reader — initIOExpanderMCP() refuses to come up on a
// colliding address instead of producing random relay behaviour.
//
// Unlike the PCF857x the MCP23017 has true push-pull outputs (25 mA sink AND
// source), so an active-HIGH relay board actually works there. Its ports also
// start as high-impedance inputs after power-on, which removes the power-up
// relay flicker in both polarities.
struct MCP23017Config {
  bool enabled = false;
  bool activeHigh = false;    // see IOExpanderConfig::activeHigh
  uint8_t address = 0x22;     // 7-bit I2C address
};

extern MCP23017Config mcp23017Config;

// ============================================================================
// RELAY PROTECTION CIRCUIT
// ============================================================================
// Magnetic switches (e.g. flap/hatch vending machines) burn out when energised
// too long. With protection enabled (installer: "Protection circuit: On") every
// output configured as "Relay" is hard-limited to MAX_DURATION_MS, whatever the
// server/LNbits asks for, and an independent timer forces the output off even
// if the main loop stalls. Servo outputs are not affected.
struct RelayProtectionConfig {
  bool enabled = false;
  static constexpr int MAX_DURATION_MS = 2000;
};

extern RelayProtectionConfig relayProtectionConfig;

// ============================================================================
// NFC MODE CONFIGURATION
// ============================================================================

struct NfcConfig {
  volatile bool emulationActive = false;  // True when card emulation task is running
  volatile bool boltcardActive = false;   // True when bolt card reader task is running
  volatile bool nfcSessionActive = false; // True during active APDU exchange (suppresses internet checks)
  volatile unsigned long pn532PauseUntil = 0; // millis() deadline while PN532 polling is paused (FD phone detection)
  bool nt3hPresent = false;              // True when NT3H2111 responded on I2C probe — gates FD pin polling
  // NT3H2111 NFC UID (7 bytes from Block 0) — used to filter out self-detection by PN532
  uint8_t nt3hNfcUid[7] = {0};
  bool nt3hNfcUidKnown = false;
};

extern NfcConfig nfcConfig;

// ============================================================================
// ACTIVITY TRACKING FOR SCREENSAVER
// ============================================================================

struct ActivityTracking {
  unsigned long lastActivityTime = 0;  // Last user activity (button/touch)
};

extern ActivityTracking activityTracking;

// ============================================================================
// UTILITY CONSTANTS
// ============================================================================

extern const char* BECH32_CHARSET;

// ============================================================================
// PIN PAD STATE (BoltCard PIN entry per LUD pinLimit proposal)
// ============================================================================

struct PinPadState {
    bool     active      = false;  // PIN pad screen is currently shown
    char     digits[7]   = {0};   // entered digits, null-terminated (max 6)
    int      numDigits   = 0;     // 0–maxDigits
    int      maxDigits   = 4;     // 4 = payment PIN, 6 = LNURL-auth teach PIN
    bool     teachMode   = false; // true: submit to /auth/teach/start (Authy)
    bool     nfcRingLogin = false; // true: PIN for NTAG 424 DNA Ring-Login
    int      attemptNum  = 0;     // failed attempts so far (shown from 1)
    int      maxAttempts = 3;
    long     amountSat   = 0;
    String   sessionId;
    String   errorMsg;
    bool     showError   = false;
    uint32_t errorStart  = 0;
    uint32_t activatedAt = 0;     // millis() when PIN pad was shown (for device-side timeout)
    bool     blocked          = false;  // card locked after maxAttempts failures
    bool     submitted        = false;  // PIN submitted to server, awaiting response
    uint32_t submittedAt      = 0;      // millis() when PIN was submitted
    bool     pendingShown     = false;  // PENDING screen drawn after submit delay
};

extern PinPadState pinPadState;

// ============================================================================
// MINI-POS MODE (Touch 3.5 only — amount entry → invoice → QR/NFC payment)
// ============================================================================

struct MiniPosConfig {
  bool   enabled = false;      // multiControl == "minipos"
  String currency = "EUR";     // ISO code or "Sat" for satoshi
  bool   decimal = true;       // true: amounts forced to 2 decimal places
  String invoiceKey = "";      // LNbits wallet Invoice/Read key (32 chars)
};

// NDEF content for the NT3H tag while no Mini-PoS invoice is pending —
// a phone tap on the idle device opens the project website.
constexpr const char MINIPOS_IDLE_TAG_URL[] = "https://zapbox.space";

extern MiniPosConfig miniPosConfig;

struct MiniPosState {
  bool   inputActive = false;        // amount entry screen is shown
  char   amount[9] = {0};            // entered amount, max 7 chars + null
  int    numChars = 0;
  uint32_t lastInputActivity = 0;    // millis() of last touch on the entry screen
                                     // (ticker-screensaver timeout, "always" mode)
  bool   amountLocked = false;       // true while "Last Pay" amount shown in orange
  uint32_t lockUntil = 0;            // millis() when the orange lock expires
  String infoMsg;                    // transient message ("No history", errors)
  uint32_t infoUntil = 0;            // millis() when infoMsg expires
  // Pending invoice (QR screen)
  bool   invoicePending = false;
  String paymentHash;
  String amountLine;                 // e.g. "23.50 EUR" — third label line on QR screen
  uint32_t invoiceCreatedAt = 0;     // millis() — for INVOICE_TIMEOUT

  void resetInput() {
    memset(amount, 0, sizeof(amount));
    numChars = 0;
    amountLocked = false;
    lockUntil = 0;
    infoMsg = "";
    infoUntil = 0;
  }
  void resetInvoice() {
    invoicePending = false;
    paymentHash = "";
    amountLine = "";
    invoiceCreatedAt = 0;
  }
};

extern MiniPosState miniPosState;

// ============================================================================
// AUTHY MODE — LNURL-auth (LUD-04) identification (Touch 3.5)
// A known wallet identifies itself via LNURL-auth and the device triggers its
// relay — like a payment, but nothing is paid. The public HTTPS service lives
// in the zapbox_extension; the device only shows the auth QR and waits for the
// existing "<pin>-<duration>" WebSocket trigger. New identities are enrolled in
// a PIN-protected teach mode (6 taps + hold). See temp/lnurlauth/lnurlauth-plan.md.
// ============================================================================

struct AuthyConfig {
  bool   enabled = false;      // multiControl == "authy"
  int    authPin = PIN_RELAY_CH01;   // CH01 — follows the board's pin map
#ifdef BOARD_JC3248W535C
  bool   ntag424Pin = true;    // Touch 3.5": PIN pad available
#else
  bool   ntag424Pin = false;   // T-Display-S3: no touch → no PIN pad
#endif
  int    authDuration = 1000;  // ms the relay stays on
  String label = "ZAPBOX Identity Trigger";  // QR-screen label (word1/word2/rest -> 3 lines)
  bool   dualPage = false;     // true = also offer a classic payment page (tab switch)
  String teachPin = "";        // one-time teach PIN from installer; cleared after teach ends (device restart)
#if !ENABLE_DISPLAY
  String authGpioMode = "relay"; // headless: output type for identity trigger (relay/servo180/servo360)
#endif
};

// The displayed auth LNURL embeds a single-use k1 (~120 s server TTL); refresh
// it well before expiry so an idle QR screen always shows a valid challenge.
constexpr uint32_t AUTHY_LNURL_REFRESH_MS = 90000;   // re-fetch k1 every 90 s (server TTL = 120 s, 30 s margin)

// Device-side backup for the teach session (server enforces the same limit and
// also sends a teach_ended WS event). If the event is missed, the device falls
// back to normal Authy operation after this timeout.
constexpr uint32_t AUTHY_TEACH_TIMEOUT_MS = 180000;  // 3 min backup (server also sends teach_ended)

extern AuthyConfig authyConfig;

struct AuthyState {
  bool   teachActive = false;        // teach session open (register QR shown)
  uint32_t teachUntil = 0;           // millis() backup 5-min timeout for the session
  bool   enrolledPrompt = false;     // "Wallet registered — one more / cancel" shown
  bool   needsRefresh = false;       // request a fresh auth/register LNURL on next loop
  bool   qrShown = false;            // identity-trigger QR is on screen (else: start screen)
  uint32_t qrShownAt = 0;            // millis() the QR screen was opened (idle timeout)
  uint32_t lnurlFetchedAt = 0;       // millis() the last auth LNURL was fetched (refresh timer)
  bool   payPage = false;            // dual-page mode: classic payment page active (else identity)
  bool   pendingTeachStart = false;  // T-Display-S3: submit teach session with empty PIN on next loop
  String infoMsg;                    // transient message (errors, status)
  uint32_t infoUntil = 0;            // millis() when infoMsg expires

  // Headless: flash LED briefly when NFC card is enrolled in teach mode
  bool teachEnrolledFlash = false;
  // Headless: 3× fast blink when NFC card is not recognised or rejected in identity mode
  bool nfcRejectedFlash = false;

  // Ring-Login NFC tap (written by NFC task on Core 0, read by loop() on Core 1)
  volatile bool nfcSunTapPending = false;  // NTAG 424 SUN tap received
  char nfcSunExternalId[48] = "";          // tagid external_id parsed from URL
  char nfcSunP[68] = "";                   // SUN p-parameter (hex, uppercase)
  char nfcSunC[36] = "";                   // SUN c-parameter (hex, uppercase)
  bool nfcSunIsTeach = false;              // true → teach-enrol, false → auth

  void reset() {
    teachActive = false;
    teachUntil = 0;
    enrolledPrompt = false;
    needsRefresh = false;
    qrShown = false;
    qrShownAt = 0;
    lnurlFetchedAt = 0;
    payPage = false;
    pendingTeachStart = false;
    infoMsg = "";
    infoUntil = 0;
    nfcSunTapPending = false;
    nfcSunIsTeach = false;
    teachEnrolledFlash = false;
    nfcRejectedFlash = false;
  }
};

extern AuthyState authyState;

// ============================================================================
// NUMERICAL PRODUCT SELECTION (Touch 3.5 multi-channel only)
// Keypad panel where the customer types the GPIO number of a product
// (5-16 direct GPIOs, 200-207 PCF8574) and gets its LNURL QR code.
// ============================================================================
#ifdef BOARD_JC3248W535C
struct ProductSelectState {
  bool     panelActive = false;   // keypad panel is shown
  char     digits[4] = {0};       // entered product number, max 3 digits + null
  int      numDigits = 0;
  String   infoMsg;               // transient error ("Product not available")
  uint32_t infoUntil = 0;         // millis() when infoMsg expires
  uint32_t lastActivity = 0;      // millis() of last touch on the panel
  // Product QR screen opened via GO
  bool     qrActive = false;
  int      qrPin = -1;            // GPIO/virtual pin whose LNURL is displayed
  uint32_t qrShownAt = 0;         // millis() — for the product timeout
  // Last pin shown, kept past the visual QR timeout so a payment settling
  // shortly after the screen reverts to idle still fires the right relay.
  // Not cleared by resetAll() — only replaced by the next GO, so it always
  // reflects "the last product a customer could plausibly have paid for".
  int      lastPin = -1;
  uint32_t lastPinShownAt = 0;

  void resetInput() {
    memset(digits, 0, sizeof(digits));
    numDigits = 0;
    infoMsg = "";
    infoUntil = 0;
  }
  void resetAll() {
    resetInput();
    panelActive = false;
    qrActive = false;
    qrPin = -1;
    qrShownAt = 0;
  }
};

extern ProductSelectState productSelectState;
#endif  // BOARD_JC3248W535C

#endif // GLOBAL_STATE_H
