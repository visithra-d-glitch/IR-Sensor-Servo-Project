#include <Servo.h>

#define IR_SENSOR_1 2   // Entry sensor
#define IR_SENSOR_2 3   // Exit sensor

#define SERVO1_PIN A1
#define SERVO2_PIN A2

Servo gateServo1;
Servo gateServo2;

int gateClosed = 0;
int gateOpen = 90;

bool gateIsClosed = false;
bool trainDetected = false;

// -------- Stable Detection ----------
bool detectStable(int pin) {
  static unsigned long lastCheck = 0;
  static int counter = 0;

  if (millis() - lastCheck >= 5) {
    lastCheck = millis();

    if (digitalRead(pin) == LOW) {
      counter++;
    } else {
      counter = 0;
    }
  }

  if (counter >= 4) {
    counter = 0;
    return true;
  }

  return false;
}
// -------------------------------------

void setup() {
  pinMode(IR_SENSOR_1, INPUT);
  pinMode(IR_SENSOR_2, INPUT);

  gateServo1.attach(SERVO1_PIN);
  gateServo2.attach(SERVO2_PIN);

  gateServo1.write(gateOpen);
  gateServo2.write(gateOpen);
}

void loop() {

  // Train arrives → Close gate
  if (detectStable(IR_SENSOR_1) && !gateIsClosed) {
    gateServo1.write(gateClosed);
    gateServo2.write(gateClosed);
    gateIsClosed = true;
    trainDetected = true;
  }

  // Train reaches exit sensor
  if (trainDetected && digitalRead(IR_SENSOR_2) == LOW) {
    
    // Wait until train fully passes exit sensor
    while (digitalRead(IR_SENSOR_2) == LOW) {
      // Do nothing, wait for clear
    }

    // Small safety delay
    delay(500);

    // Open gate
    gateServo1.write(gateOpen);
    gateServo2.write(gateOpen);

    gateIsClosed = false;
    trainDetected = false;
  }
}