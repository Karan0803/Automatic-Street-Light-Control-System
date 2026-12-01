/*
 * Automatic Street Light Control System
 * Board  : Arduino Uno
 * Author : Karan K
 *
 * - LDR detects day / night (with hysteresis so the lamp does not flicker at dusk)
 * - PIR detects people or vehicles at night
 * - Night + no motion  -> lamp dimmed to save energy
 * - Night + motion     -> lamp at full brightness for a hold time
 * - Day                -> lamp off
 * - Brightness changes fade smoothly (PWM through a logic-level MOSFET)
 */

// ---------------- Pins ----------------
const uint8_t LDR_PIN    = A0;  // LDR + 10k divider
const uint8_t PIR_PIN    = 2;   // HC-SR501 output
const uint8_t LAMP_PIN   = 9;   // PWM -> MOSFET gate (IRLZ44N)
const uint8_t STATUS_LED = 13;  // on-board LED shows motion

// ---------------- Settings ----------------
// LDR wired 5V -> LDR -> A0 -> 10k -> GND, so darker = lower reading.
const int DARK_THRESHOLD  = 300;  // below this -> night
const int LIGHT_THRESHOLD = 400;  // above this -> day (gap = hysteresis)

const uint8_t DIM_LEVEL   = 50;   // 0-255 PWM when no motion at night (~20%)
const uint8_t FULL_LEVEL  = 255;  // PWM when motion detected
const unsigned long MOTION_HOLD_MS = 15000;  // stay bright after last motion
const unsigned long FADE_STEP_MS   = 8;      // speed of fading
const unsigned long REPORT_MS      = 1000;

bool isNight = false;
unsigned long lastMotionMs = 0;
uint8_t currentLevel = 0;
unsigned long lastFadeMs = 0;
unsigned long lastReportMs = 0;

int readLdr() {
  long sum = 0;
  for (uint8_t i = 0; i < 10; i++) sum += analogRead(LDR_PIN);
  return sum / 10;
}

void updateDayNight(int ldr) {
  if (!isNight && ldr < DARK_THRESHOLD)  isNight = true;
  if (isNight  && ldr > LIGHT_THRESHOLD) isNight = false;
}

uint8_t targetLevel(bool motionActive) {
  if (!isNight) return 0;
  return motionActive ? FULL_LEVEL : DIM_LEVEL;
}

void fadeTowards(uint8_t target) {
  if (millis() - lastFadeMs < FADE_STEP_MS) return;
  lastFadeMs = millis();
  if (currentLevel < target) currentLevel++;
  else if (currentLevel > target) currentLevel--;
  analogWrite(LAMP_PIN, currentLevel);
}

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(LAMP_PIN, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);
  analogWrite(LAMP_PIN, 0);
  Serial.println(F("Automatic Street Light - PIR sensor warming up (30 s)..."));
  delay(30000);  // HC-SR501 needs time to settle after power-up
  Serial.println(F("Ready"));
}

void loop() {
  int ldr = readLdr();
  updateDayNight(ldr);

  if (digitalRead(PIR_PIN) == HIGH) lastMotionMs = millis();
  bool motionActive = (lastMotionMs != 0) && (millis() - lastMotionMs < MOTION_HOLD_MS);
  digitalWrite(STATUS_LED, motionActive);

  fadeTowards(targetLevel(motionActive));

  if (millis() - lastReportMs >= REPORT_MS) {
    lastReportMs = millis();
    Serial.print(F("LDR: "));      Serial.print(ldr);
    Serial.print(F(" | Mode: "));  Serial.print(isNight ? F("NIGHT") : F("DAY"));
    Serial.print(F(" | Motion: ")); Serial.print(motionActive ? F("YES") : F("NO"));
    Serial.print(F(" | Lamp: "));  Serial.print(currentLevel * 100 / 255); Serial.println('%');
  }
}
