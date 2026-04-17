#include "rssi.h"
#include <Arduino.h>
#include <math.h>

const int RssiPin = A2;
const int Power = 50; //Sende styrke (må finne ut om enhet skal være mW eller dBm)
const int Propagation = 2; //Signal svekkelse (2 for friluft, 4 for hindringer som bygg osv)

const float ReferencePower = 2.7; //Referansestyrke (målt RSSI på 1 meters avstand).

// Første filter: glidende gjennomsnitt av råmålinger
const int numSamples = 10;
int samples[numSamples];
int sampleIndex = 0;
int sum = 0;

// Andre filter: gjennomsnitt av filteredValue over 1 sekund
const int timeSamples = 500;   // 10 målinger * 100 ms = 1 sekund
int timeBuffer[timeSamples];
int timeIndex = 0;
int timeSum = 0;

void rssiSetup() {
  pinMode(RssiPin, INPUT);

  for (int i = 0; i < numSamples; i++) {
    samples[i] = 0;
  }

  for (int i = 0; i < timeSamples; i++) {
    timeBuffer[i] = 0;
  }
}

float readRssiData() {
  // Les rå RSSI-verdi
  float newValue = analogRead(RssiPin);

  // Konverterer rå verdi til log base 10
  float unfilteredLogValue = log10(newValue);
  
  
  // Første filter: glidende gjennomsnitt
  sum -= samples[sampleIndex];
  samples[sampleIndex] = newValue;
  sum += samples[sampleIndex];
  sampleIndex = (sampleIndex + 1) % numSamples;

  float filteredValue = sum / numSamples;

  // Konverterer glidende gjennomsnitt verdi til log base 10
  float filteredLogValue = log10(filteredValue);

  // Rekner ut distanse ut fra filtrert log RSSI verdier (RefPower og Propagation må kanskje justerast)
  float Distance = pow(10.0 , ((ReferencePower - filteredLogValue) / (10 * Propagation)));

  return newValue;

  /*
  // Andre filter: 1-sekunds gjennomsnitt av filteredValue
  timeSum -= timeBuffer[timeIndex];
  timeBuffer[timeIndex] = filteredValue;
  timeSum += timeBuffer[timeIndex];
  timeIndex = (timeIndex + 1) % timeSamples;

  float oneSecAverage = timeSum / timeSamples;

  int Distance = 10 * ((Power-filteredValue)/10*Propagation);  //Omregning av Rssi til distanse
  */

  // Skriv ut verdier

/*   Serial.print(">");

  Serial.print("unfiltered_raw:");
  Serial.print(newValue);
  Serial.print(",");

  Serial.print("filtered_raw:");
  Serial.print(filteredValue);
  Serial.print(",");

  Serial.print("unfiltered_log:");
  Serial.print(unfilteredLogValue);
  Serial.print(",");

  Serial.print("filtered_log:");
  Serial.print(filteredLogValue);
  Serial.print(",");

  Serial.print("distance:");
  Serial.print(Distance);

  Serial.println(); */


  /*
  if (oneSecAverage < 350) {

     Serial.print(">");

    Serial.print("var2:");
    Serial.print(20);
    Serial.println();
  }

  else if (oneSecAverage > 350 & oneSecAverage < 420) {

     Serial.print(">");

    Serial.print("var2:");
    Serial.print(10);
    Serial.println();
  }

  else if (oneSecAverage > 420) {

     Serial.print(">");

    Serial.print("var2:");
    Serial.print(3);
    Serial.println();
  }

  else {

    Serial.print(">");

    Serial.print("var2:");
    Serial.print(40);
    Serial.println();
  }
    */
}