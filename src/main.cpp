#include "Arduino.h"

const byte PHOTORESISTER_PIN = A0;

const unsigned BATTERY_CAPACITY = 50000;

unsigned int battery_level = 0;

void print_battery_charge_percent ();

void setup () {
  pinMode(PHOTORESISTER_PIN, INPUT);

  Serial.begin(9600);
}

void loop() {
  if (battery_level < BATTERY_CAPACITY) {
    battery_level += analogRead(PHOTORESISTER_PIN);
  } else if (battery_level > BATTERY_CAPACITY) {
    battery_level = BATTERY_CAPACITY;
  }
  delay(100);
  print_battery_charge_percent();
}

void print_battery_charge_percent () {
  if (battery_level < BATTERY_CAPACITY) {
    Serial.print(((double)battery_level / (double)BATTERY_CAPACITY) * 100);
    Serial.print("\n");
  } else if (battery_level > BATTERY_CAPACITY) {
    Serial.print("Battery is fully charged.\n");
  }
}