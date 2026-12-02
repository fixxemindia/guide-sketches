const int GAS_PIN = A0;
const int DO_PIN = 2;
const int LED_PIN = 7;
const int BUZZER_PIN = 8;

// The DO level your module gives above its threshold, found with mq2-readings.ino.
const int DO_ACTIVE = LOW;

const unsigned long WARMUP_MS = 180000UL;
const unsigned long SAMPLE_MS = 100;
const unsigned long REPORT_MS = 1000;
const unsigned long BEEP_MS = 250;
const int BASELINE_SAMPLES = 50;
const int ALARM_MARGIN = 100;
const int CLEAR_MARGIN = 50;

enum State { WARMING_UP, LEARNING, WATCHING, ALARM };

State state = WARMING_UP;
unsigned long lastSample = 0;
unsigned long lastReport = 0;
unsigned long lastBeep = 0;
long baselineSum = 0;
int baselineCount = 0;
int baseline = 0;
int gas = 0;
bool doActive = false;
bool buzzerOn = false;

void setAlarm(bool on, unsigned long now) {
  digitalWrite(LED_PIN, on ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
  buzzerOn = on;
  lastBeep = now;
  Serial.println(on ? "ALARM" : "Clear");
}

void updateState(unsigned long now) {
  switch (state) {
    case WARMING_UP:
      if (now >= WARMUP_MS) {
        state = LEARNING;
        Serial.println("Learning the clean-air baseline");
      }
      break;
    case LEARNING:
      baselineSum += gas;
      baselineCount++;
      if (baselineCount >= BASELINE_SAMPLES) {
        baseline = (int)(baselineSum / BASELINE_SAMPLES);
        state = WATCHING;
        Serial.print("Baseline: ");
        Serial.println(baseline);
      }
      break;
    case WATCHING:
      if (gas >= baseline + ALARM_MARGIN || doActive) {
        state = ALARM;
        setAlarm(true, now);
      }
      break;
    case ALARM:
      // Stop only well below the start level, so the buzzer does not chatter.
      if (gas < baseline + CLEAR_MARGIN && !doActive) {
        state = WATCHING;
        setAlarm(false, now);
      }
      break;
  }
}

void report(unsigned long now) {
  if (state == WARMING_UP) {
    unsigned long left = now < WARMUP_MS ? WARMUP_MS - now : 0UL;
    Serial.print("warmup_s:");
    Serial.println(left / 1000);
    return;
  }
  Serial.print("gas:");
  Serial.print(gas);
  if (state != LEARNING) {
    Serial.print(",threshold:");
    Serial.print(baseline + ALARM_MARGIN);
  }
  Serial.println();
}

void setup() {
  Serial.begin(9600);
  pinMode(DO_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  unsigned long now = millis();

  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    gas = analogRead(GAS_PIN);
    doActive = digitalRead(DO_PIN) == DO_ACTIVE;
    updateState(now);
  }

  if (state == ALARM && now - lastBeep >= BEEP_MS) {
    lastBeep = now;
    buzzerOn = !buzzerOn;
    digitalWrite(BUZZER_PIN, buzzerOn ? HIGH : LOW);
  }

  if (now - lastReport >= REPORT_MS) {
    lastReport = now;
    report(now);
  }
}
