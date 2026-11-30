#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

constexpr uint8_t CHANNEL = 5;
constexpr uint16_t LOW_US = 1300;
constexpr uint16_t MID_US = 1650;
constexpr uint16_t HIGH_US = 2000;
constexpr int STEP_US = 10;

Adafruit_PWMServoDriver pwm(0x40);
uint16_t pulseUs = LOW_US;
bool ready = false;

void setup() {
  Serial.begin(115200);
  Wire.begin(11, 12);
  Wire.setClock(100000);
  if (!pwm.begin()) {
    Serial.println("PCA9685 initialization failed.");
    return;
  }

  pwm.setPWMFreq(50);
  delay(10);
  for (uint8_t channel = 0; channel < 16; ++channel) {
    pwm.setPWM(channel, 0, 4096);
  }

  ready = true;
  Serial.println("CH5: a=1300, b=1650, c=2000, +/-=10 us, x=output off");
}

void loop() {
  if (!ready || !Serial.available()) return;

  switch (Serial.read()) {
    case 'a': pulseUs = LOW_US; break;
    case 'b': pulseUs = MID_US; break;
    case 'c': pulseUs = HIGH_US; break;
    case '+': pulseUs = constrain(int(pulseUs) + STEP_US, int(LOW_US), int(HIGH_US)); break;
    case '-': pulseUs = constrain(int(pulseUs) - STEP_US, int(LOW_US), int(HIGH_US)); break;
    case 'x':
      pwm.setPWM(CHANNEL, 0, 4096);
      Serial.println("CH5 output disabled.");
      return;
    default: return;
  }

  pwm.writeMicroseconds(CHANNEL, pulseUs);
  Serial.print("CH5 commanded pulse (us): ");
  Serial.println(pulseUs);
}
