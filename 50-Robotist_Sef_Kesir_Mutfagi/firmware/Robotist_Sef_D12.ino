/* Robotist Şef — Arduino Uno / HC-SR04 + buton.
 * mBlock 5 Arduino C düzenleyicisinde Yükle. USB 115200 baud.
 * HC-SR04 TRIG D3, ECHO D2; joystick SW D12 ile GND arasında, INPUT_PULLUP.
 * A0, A1 ve D11 kullanılmaz. Ek kütüphane ve harici direnç gerekmez.
 * Tek yönlü resmî Upload Mode Broadcast çerçevesi, konu "sef".
 * Değer: sürüm1 + cm(3 hane) + basılı(1) + basış sayacı(10) + ölçüm sayacı(10).
 * Yankı kesmesi ve sürekli buton örnekleme: pulseIn / delay(100) kullanılmaz.
 */
#include <Arduino.h>
#include <util/atomic.h>

const uint8_t TRIG_PIN = 3, ECHO_PIN = 2, BUTTON_PIN = 12;
const uint32_t DEBOUNCE_MS = 18, PERIOD_US = 70000, ECHO_TIMEOUT_US = 30000;

struct ButtonState {
  bool candidate, stable, armed;
  uint32_t changedAt, presses;
  void begin(bool down, uint32_t now) {
    candidate = stable = down; armed = !down; changedAt = now; presses = 0;
  }
  void update(bool down, uint32_t now) {
    if (down != candidate) { candidate = down; changedAt = now; }
    // Unsigned subtraction remains valid across the millis() rollover.
    if (candidate != stable && uint32_t(now - changedAt) >= DEBOUNCE_MS) {
      stable = candidate;
      if (!stable) armed = true;
      else if (armed) { ++presses; armed = false; }
    }
  }
} button;

volatile bool echoArmed = false, echoHighSeen = false, echoDone = false;
volatile uint32_t echoRise = 0, echoWidth = 0;
bool ranging = false;
uint32_t triggeredAt = 0, lastTrigger = 0, sampleCounter = 0;

void echoChanged() {
  if (!echoArmed) return;
  const uint32_t now = micros();
  if (digitalRead(ECHO_PIN) == HIGH) { echoRise = now; echoHighSeen = true; }
  else if (echoHighSeen) {
    echoWidth = uint32_t(now - echoRise); echoDone = true; echoArmed = false;
  }
}

void sendReading(uint16_t cm) {
  char value[26];
  snprintf(value, sizeof(value), "1%03u%u%010lu%010lu", unsigned(cm),
           unsigned(button.stable), (unsigned long)button.presses,
           (unsigned long)++sampleCounter);
  // Same 0xFF,0x55 / 0x46 / type 2 envelope as Makeblock OfflineBroadcast.
  // 3-byte topic + 25-byte value stays within the official parser's limit.
  const uint8_t header[] = {0xff, 0x55, 34, 0, 1, 0x46, 2, 3, 's', 'e', 'f', 25};
  Serial.write(header, sizeof(header));
  Serial.write((const uint8_t *)value, 25);
  Serial.write((uint8_t)13); Serial.write((uint8_t)10);
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT); digitalWrite(TRIG_PIN, LOW);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  button.begin(digitalRead(BUTTON_PIN) == LOW, millis());
  Serial.begin(115200);
  attachInterrupt(digitalPinToInterrupt(ECHO_PIN), echoChanged, CHANGE);
  lastTrigger = micros() - PERIOD_US;
}

void loop() {
  button.update(digitalRead(BUTTON_PIN) == LOW, millis());
  const uint32_t now = micros();
  if (!ranging && uint32_t(now - lastTrigger) >= PERIOD_US) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
      echoDone = false; echoHighSeen = false; echoWidth = 0; echoArmed = true;
    }
    triggeredAt = lastTrigger = now; ranging = true;
    digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10); digitalWrite(TRIG_PIN, LOW);
  }
  bool done; uint32_t width;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { done = echoDone; width = echoWidth; }
  if (ranging && (done || uint32_t(now - triggeredAt) >= ECHO_TIMEOUT_US)) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { echoArmed = false; }
    ranging = false;
    // Rounded cm; an invalid or timed-out echo publishes 0, never a stale value.
    uint16_t cm = done && width >= 116 && width <= 23200 ? (width + 29) / 58 : 0;
    sendReading(cm);
  }
  // Drain unused PC acknowledgements without delaying sensor/button sampling.
  while (Serial.available() > 0) Serial.read();
}
