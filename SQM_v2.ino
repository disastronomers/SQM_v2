#include "SQM_TSL2591.h"
#include <Adafruit_BMP085.h>
#include <Adafruit_Sensor.h>
#include <avr/wdt.h>
#include <Wire.h>
#include <math.h>

SQM_TSL2591 sqm(2591);
Adafruit_BMP085 bmp;

const char PROTOCOL_NUMBER[] = "00000002";
const char MODEL_NUMBER[] = "00000003";
const char FEATURE_NUMBER[] = "00000001";
const char SERIAL_NUMBER[] = "00000000";

bool bmpAvailable = false;
bool sqmAvailable = false;

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  wdt_enable(WDTO_8S);
  wdt_reset();

  bmpAvailable = bmp.begin();
  sqmAvailable = sqm.begin();
  if (sqmAvailable) {
    sqm.config.gain = TSL2591_GAIN_LOW;
    sqm.config.time = TSL2591_INTEGRATIONTIME_200MS;
    sqm.configSensor();
    sqm.setCalibrationOffset(0.0F);
    sqm.verbose = false;
  }
}

void sendReading() {
  if (!sqmAvailable) {
    Serial.println("r, -1.00m,0000005915Hz,0000000000c,0000000.000s,   0.0C");
    return;
  }

  wdt_reset();
  const float temperature = bmpAvailable ? bmp.readTemperature() : NAN;
  sqm.takeReading();

  if (isnan(sqm.mpsas) || isinf(sqm.mpsas)) {
    Serial.println("r, -1.00m,0000005915Hz,0000000000c,0000000.000s,   0.0C");
    return;
  }

  String response;
  String temp_string;

  if (sqm.mpsas < 10.0F) {
    response = "r,  ";
  } else if (sqm.mpsas < 0) {
    response = "r,";
  } else {
    response = "r, ";
  }

  if (isnan(temperature) || isinf(temperature)) {
    temp_string = ",   0.0C";
  } else if (temperature < 0.0F) {
    temp_string = ",  " + String(temperature, 1) + "C";
  } else if (temperature < 10.0F) {
    temp_string = ",   " + String(temperature, 1) + "C";
  } else {
    temp_string = ",  " + String(temperature, 1) + "C";
  }

  String response_line = String(response + String(sqm.mpsas, 2) +
                        "m,0000005915Hz,0000000000c,0000000.000s" + temp_string);

  Serial.println(response_line);
}

void loop() {
  wdt_reset();
  if (Serial.available() <= 0) return;

  const char command = Serial.read();
  digitalWrite(LED_BUILTIN, HIGH);

  if (command == 'i') {
    Serial.print("i,");
    Serial.print(PROTOCOL_NUMBER);
    Serial.print(",");
    Serial.print(MODEL_NUMBER);
    Serial.print(",");
    Serial.print(FEATURE_NUMBER);
    Serial.print(",");
    Serial.println(SERIAL_NUMBER);
  } else if (command == 'r') {
    sendReading();
  }

  digitalWrite(LED_BUILTIN, LOW);
  wdt_reset();
}
