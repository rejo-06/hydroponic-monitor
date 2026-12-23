
#include <WaziDev.h>

WaziDev wazidev;

// Hardware pins
const int SENSOR_PIN = A0;
const int SENSOR_POWER = 7;
const int BUZZER = A1;
const int LED = A2;

// Water-level thresholds
const int FULL_MIN = 300;
const int HALF_MIN = 200;
const int EMPTY_MAX = 100;

// Timing intervals
const unsigned long READ_INTERVAL = 500;
const unsigned long BLINK_INTERVAL = 150;
const unsigned long BUZZER_INTERVAL = 500;

// Water-level stages
enum WaterStage {
  FULL,
  HALF,
  QUARTER,
  EMPTY,
  UNKNOWN
};

// Timing variables
unsigned long lastRead = 0;
unsigned long lastBlink = 0;
unsigned long lastBuzzerToggle = 0;

// Sensor and alert states
int level = 0;
WaterStage stage = UNKNOWN;

bool ledState = false;
bool buzzerState = false;

// Read the water-level sensor
int readLevel() {
  digitalWrite(SENSOR_POWER, HIGH);
  delay(10);

  int value = analogRead(SENSOR_PIN);

  digitalWrite(SENSOR_POWER, LOW);
  return value;
}

// Determine the water-level stage
WaterStage getWaterStage(int value) {
  if (value >= FULL_MIN) {
    return FULL;
  } else if (value >= HALF_MIN) {
    return HALF;
  } else if (value > EMPTY_MAX) {
    return QUARTER;
  } else {
    return EMPTY;
  }
}

// Toggle the buzzer at regular intervals
void updateBuzzer(unsigned long now) {
  if (now - lastBuzzerToggle >= BUZZER_INTERVAL) {
    lastBuzzerToggle = now;
    buzzerState = !buzzerState;
  }

  digitalWrite(BUZZER, buzzerState);
}

// Control the LED and buzzer
void updateAlerts(unsigned long now) {
  if (stage == FULL || stage == HALF) {
    // Full or half tank
    ledState = false;
    buzzerState = false;

    digitalWrite(LED, LOW);
    digitalWrite(BUZZER, LOW);

  } else if (stage == QUARTER) {
    // Quarter tank: LED on, buzzer active
    ledState = true;
    digitalWrite(LED, HIGH);

    updateBuzzer(now);

  } else if (stage == EMPTY) {
    // Empty tank: flashing LED and buzzer
    if (now - lastBlink >= BLINK_INTERVAL) {
      lastBlink = now;
      ledState = !ledState;
    }

    digitalWrite(LED, ledState);

    updateBuzzer(now);
  }
}

void setup() {
  Serial.begin(38400);

  pinMode(SENSOR_POWER, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  digitalWrite(SENSOR_POWER, LOW);
  digitalWrite(BUZZER, LOW);
  digitalWrite(LED, LOW);
}

void loop() {
  unsigned long now = millis();

  // Read the sensor every 500 milliseconds
  if (now - lastRead >= READ_INTERVAL) {
    lastRead = now;

    level = readLevel();
    stage = getWaterStage(level);

    // Send sensor reading to the Raspberry Pi dashboard
    serialPrintf("Sensor reading: %d\n", level);
  }

  // Update alerts only after the first sensor reading
  if (stage != UNKNOWN) {
    updateAlerts(now);
  }
}
