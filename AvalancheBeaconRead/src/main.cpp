#include <Arduino.h>
#include "rssi.h"
#include "angle.h"
#include "variables.h"

void setup() {
  angleSetup();
  rssiSetup();

  Serial.begin(115200);
}

void loop() {
  // Les alle sensorer
  bool onFlagPrev = angleVals.onFlag;

  int Direction = readAngle();
  float rssi = readRssiData();

  sensorHistory.rssiStored.push_back(rssi);
  if (sensorHistory.rssiStored.size() > 25) {
    sensorHistory.rssiStored.erase(sensorHistory.rssiStored.begin());
  }

  if (Serial && Serial.availableForWrite() > 25 && onFlagPrev != angleVals.onFlag && angleVals.onFlag) {
    float maxRssi = sensorHistory.rssiStored[0];
    for (int i = 1; i < 25; i++) {
      if (sensorHistory.rssiStored[i] > maxRssi) {
        maxRssi = sensorHistory.rssiStored[i];
      }
    }

    Serial.print("#");
    if (Direction == 0) {
     
    }
    else if (Direction == 1) {
      Serial.print("0"); //Venstre
    }
    else if (Direction == 2) {
      Serial.print("1"); //Litt venstre
    }
    else if (Direction == 3) {
      Serial.print("2"); //Fram
    }
    else if (Direction == 4) {
      Serial.print("3"); //Litt høyre
    }
    else if (Direction == 5) {
      Serial.print("4"); //Høyre
    }
    Serial.print("&");
    Serial.print(maxRssi);
    Serial.println("!");
  } else if (false) {
    for (int i = 0; i<100; i++) {
      Serial.print(sensorHistory.rssiStored[i]);
      Serial.print("\n");
    }
  }

  for (int i = 0; i < 5; i++) {
    Serial.print(angleVals.sensorValues[i]);
    Serial.print(", ");
  } Serial.print("\n");

  delay(20);
}