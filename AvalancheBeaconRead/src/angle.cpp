#include "angle.h"
#include "variables.h"
#include <Arduino.h>

// Antall sensorer (A9 til A5 = 5 sensorer)
const int numSensors = 5;

// Sensorpinner
int sensorPins[numSensors] = {A9, A8, A7, A6, A5};


// Retning
int Direction = 0;

void angleSetup() {
  // Sett alle sensorpinner som input
  for (int i = 0; i < numSensors; i++) {
    pinMode(sensorPins[i], INPUT);
  }
}


int readAngle() {
  // Les alle sensorer

  for (int i = 0; i < numSensors; i++) {
    angleVals.sensorValues[i] = analogRead(sensorPins[i]);
  }

  // Finn høyeste verdi
  int minValue = angleVals.sensorValues[0];
  int maxValue = angleVals.sensorValues[0];
  int maxIndex = 0;

  for (int i = 1; i < numSensors; i++) {
    if (angleVals.sensorValues[i] > maxValue) {
      maxValue = angleVals.sensorValues[i];
      maxIndex = i;
    } else if (angleVals.sensorValues[i] < minValue) {
      minValue = angleVals.sensorValues[i];
    }
  }

  // Bestem retning
  if (maxValue - minValue > 500) {
    Direction = maxIndex+1;
    angleVals.onFlag = true;
  } else {
    Direction = 0;
    angleVals.onFlag = false;
  }

  return Direction;
}