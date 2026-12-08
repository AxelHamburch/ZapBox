#include "TouchAXS15231B.h"
#include "GlobalState.h"

// I²C address (7-bit) of the AXS15231B touch controller
#define AXS_ADDR 0x3B

// Native panel dimensions (the touch sensor reports raw values in this range)
#define PANEL_W 320
#define PANEL_H 480

// Read window: 1 touch point => 1*6 + 2 = 8 response bytes.
// The 11-byte command sequence is fixed; the embedded length matches.
static const uint8_t kReadCmd[11] = {
  0xB5, 0xAB, 0xA5, 0x5A,
  0x00, 0x00, 0x00, 0x08,    // length high/low (= 8 bytes)
  0x00, 0x00, 0x00
};

TouchAXS15231B::TouchAXS15231B(TwoWire &wire, int sda, int scl, int rst, int irq)
  : _wire(&wire), _sda(sda), _scl(scl), _rst(rst), _irq(irq),
    _initialized(false), _x(0), _y(0), _points(0), _gesture(0),
    _lastReadMs(0), _lastTouchMs(0), _errCount(0),
    _wasPressed(false), _releaseEdgePending(false),
    _drvPressed(false), _pressPending(false), _pendX(0), _pendY(0), _pendGesture(0), _pendMs(0),
    _snapX(0), _snapY(0), _snapGesture(0), _snapPressed(false) {}

bool TouchAXS15231B::probe() {
  _wire->beginTransmission(AXS_ADDR);
  return (_wire->endTransmission() == 0);
}

bool TouchAXS15231B::begin() {
  _wire->begin(_sda, _scl, 400000);   // 400 kHz on the touch-only bus

  if (_rst >= 0) {
    pinMode(_rst, OUTPUT);
    digitalWrite(_rst, LOW);
    delay(20);
    digitalWrite(_rst, HIGH);
    delay(50);
  }
  if (_irq >= 0) {
    pinMode(_irq, INPUT);
  }

  if (!probe()) {
    Serial.printf("[TOUCH] AXS15231B not found at 0x%02X (SDA=%d SCL=%d)\n",
                  AXS_ADDR, _sda, _scl);
    return false;
  }

  Serial.printf("[TOUCH] AXS15231B found at 0x%02X (SDA=%d SCL=%d)\n",
                AXS_ADDR, _sda, _scl);
  _initialized = true;
  return true;
}

bool TouchAXS15231B::readTouchData() {
  if (!_initialized) return false;

  // Cache window = effective sampling interval (available() reads at most once
  // per window). 30 ms (~33 Hz) was missing quick taps on small buttons, so use
  // 18 ms (~55 Hz). The earlier bus-stuck issue at 10 ms is now guarded by the
  // response draining below, so a faster-but-not-extreme poll is safe.
  unsigned long now = millis();
  if (now - _lastReadMs < 18) return _points > 0;
  _lastReadMs = now;

  // Send the 11-byte read command
  _wire->beginTransmission(AXS_ADDR);
  _wire->write(kReadCmd, sizeof(kReadCmd));
  uint8_t txStatus = _wire->endTransmission();
  if (txStatus != 0) {
    _errCount++;
    if (_errCount == 1 || (_errCount % 200) == 0) {
      Serial.printf("[TOUCH] write fail (status=%u, count=%lu)\n",
                    txStatus, _errCount);
    }
    if (_errCount >= 50) attemptRecovery();
    _points = 0;
    return false;
  }

  // Read 8-byte response
  uint8_t buf[8] = {0};
  uint8_t got = _wire->requestFrom((uint8_t)AXS_ADDR, (uint8_t)sizeof(buf));
  if (got != sizeof(buf)) {
    _errCount++;
    if (_errCount == 1 || (_errCount % 200) == 0) {
      Serial.printf("[TOUCH] read short (got=%u, count=%lu)\n",
                    got, _errCount);
    }
    if (_errCount >= 50) attemptRecovery();
    // Drain any leftover bytes so the next read starts clean
    while (_wire->available()) _wire->read();
    _points = 0;
    return false;
  }
  for (uint8_t i = 0; i < got; i++) {
    if (_wire->available()) buf[i] = _wire->read();
  }
  // Drain any unread bytes (defensive — should be none if got == 8)
  while (_wire->available()) _wire->read();

  // Made it through a full transaction — reset error counter
  _errCount = 0;

  _gesture = buf[0];
  uint8_t numPts = buf[1];

  // 0xFF is the sensor's idle/no-touch marker (not 0). Treat anything outside
  // [1..2] as "no touch".
  if (numPts == 0 || numPts > 2) {
    // Release debounce: the AXS15231B intermittently reports no-touch for a
    // single read in the middle of a held press, which would otherwise split
    // one touch into many false press/release edges (observed as dozens of
    // "taps" per second). Keep reporting the last press for a short grace
    // window so a held finger stays a single, stable press.
    if (_points > 0 && (now - _lastTouchMs) < 60) {
      return true;   // keep last _x/_y/_points — still "pressed"
    }
    _points = 0;
    _drvPressed = false;
    return false;
  }
  _points = numPts;
  _lastTouchMs = now;

  // Native portrait coords from the sensor (tx: 0..PANEL_W-1, ty: 0..PANEL_H-1)
  uint16_t tx = ((buf[2] & 0x0F) << 8) | buf[3];
  uint16_t ty = ((buf[4] & 0x0F) << 8) | buf[5];

  // Out-of-range coordinates (typically 0xFFF) are a phantom/invalid frame, not
  // a finger. Clamping them produced a permanent fake touch at the panel edge
  // with a latched swipe gesture, so treat the frame as "no touch" instead.
  if (tx >= PANEL_W || ty >= PANEL_H) {
    _gesture = 0;
    _points = 0;
    _drvPressed = false;
    return false;
  }

  // Convert to logical canvas coordinates matching DisplayTouch.cpp's putPixel mapping.
  // Physical panel: 320 wide × 480 tall (portrait native).
  //   h  (default): 90° CCW  → lx = ty,       ly = 319 - tx
  //   hi           : 90° CW  → lx = 479 - ty,  ly = tx
  //   v            : direct  → lx = tx,         ly = ty
  //   vi           : 180°    → lx = 319 - tx,   ly = 479 - ty
  const String &ori = displayConfig.orientation;
  if (ori == "hi") {
    _x = 479 - ty;
    _y = tx;
  } else if (ori == "v") {
    _x = tx;
    _y = ty;
  } else if (ori == "vi") {
    _x = 319 - tx;
    _y = 479 - ty;
  } else {
    // h (default): 90° CCW
    _x = ty;
    _y = 319 - tx;
  }

  // Latch the finger-down (rising edge at driver level, whoever read it)
  if (!_drvPressed) {
    _drvPressed   = true;
    _pressPending = true;
    _pendX        = _x;
    _pendY        = _y;
    _pendGesture  = _gesture;
    _pendMs       = now;
  }
  return true;
}

void TouchAXS15231B::attemptRecovery() {
  Serial.println("[TOUCH] attempting bus recovery — re-initializing Wire1");
  _wire->end();
  delay(20);
  _wire->begin(_sda, _scl, 400000);
  delay(20);
  // Reset edge-detection state so a stale "press" doesn't survive a recovery
  _wasPressed = false;
  _releaseEdgePending = false;
  _drvPressed = false;
  _pressPending = false;
  _points = 0;
  // Probe again — if it still doesn't respond, leave _errCount where it is so
  // we keep trying every 50 calls (rather than spamming recovery every tick).
  if (probe()) {
    Serial.println("[TOUCH] bus recovery OK, sensor responding again");
    _errCount = 0;
  } else {
    Serial.println("[TOUCH] bus recovery failed, sensor still silent");
  }
}

bool TouchAXS15231B::available() {
  if (!_initialized) return false;

  // If a previous poll observed a press→release transition, surface ONE more
  // "available" event so the consumer can update its `wasTouched` state with
  // isPressed()=false (mirrors the CST816+IRQ behavior on T-Display-S3).
  if (_releaseEdgePending) {
    _releaseEdgePending = false;
    setSnapshot(false);
    return true;
  }

  bool currentlyPressed = readTouchData();   // updates _points

  // A latched tap that was already released and not picked up within 1 s is
  // stale (main loop was blocked) — drop it instead of acting on it later.
  if (_pressPending && !currentlyPressed && millis() - _pendMs > 1000) {
    _pressPending = false;
  }

  if (_wasPressed) {
    if (!currentlyPressed) {
      // Release edge — return true once now so the consumer sees pressed=false
      _wasPressed = false;
      setSnapshot(false);
      return true;
    }
    if (_pressPending) {
      // The finger was lifted and put down again between two polls (seen
      // only by another caller). Report the release now; the pending press
      // is reported on the next poll.
      _wasPressed = false;
      setSnapshot(false);
      return true;
    }
    setSnapshot(true);   // still held
    return true;
  }

  if (_pressPending) {
    // New press — possibly already released (short tap that fell between two
    // polls). Report it once with the coordinates of the finger-down.
    _pressPending = false;
    _wasPressed   = true;
    _snapX        = _pendX;
    _snapY        = _pendY;
    _snapGesture  = _pendGesture;
    _snapPressed  = true;
    if (!currentlyPressed) _releaseEdgePending = true;  // release on next poll
    return true;
  }
  if (currentlyPressed) {
    // Defensive: pressed without a latched edge (should not happen)
    _wasPressed = true;
    setSnapshot(true);
    return true;
  }

  setSnapshot(false);
  return false;
}

void TouchAXS15231B::setSnapshot(bool pressed) {
  _snapX       = _x;
  _snapY       = _y;
  _snapGesture = _gesture;
  _snapPressed = pressed;
}

void TouchAXS15231B::getSnapshot(uint8_t &gesture, uint16_t &x, uint16_t &y, bool &pressed) {
  gesture = _snapGesture;
  x       = _snapX;
  y       = _snapY;
  pressed = _snapPressed;
}

bool TouchAXS15231B::isPressed() {
  if (!_initialized) return false;
  readTouchData();
  return _points > 0;
}

uint8_t TouchAXS15231B::getGesture() {
  if (!_initialized) return 0;
  readTouchData();
  return _gesture;
}

uint16_t TouchAXS15231B::getX() {
  if (!_initialized) return 0;
  readTouchData();
  return _x;
}

uint16_t TouchAXS15231B::getY() {
  if (!_initialized) return 0;
  readTouchData();
  return _y;
}

uint8_t TouchAXS15231B::getTouchPoints() {
  if (!_initialized) return 0;
  readTouchData();
  return _points;
}
