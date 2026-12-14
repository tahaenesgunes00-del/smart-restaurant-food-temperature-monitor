/*
  Smart Restaurant Food Temperature Monitoring System
  ESP32 + DS18B20 + status LEDs + buzzer
  Prototype / simulation only. Not a certified food-safety instrument.
*/

#include <OneWire.h>
#include <DallasTemperature.h>

const int ONE_WIRE_BUS = 4;
const int GREEN_LED = 27;
const int RED_LED = 26;
const int BUZZER = 25;

// Design threshold for this prototype: alert above 5.0 C.
// Verify food-specific legal and HACCP limits with the competent authority.
const float MAX_TEMP_C = 5.0;

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

unsigned long lastRead = 0;
const unsigned long READ_INTERVAL_MS = 2000;

void setNormal() {
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  noTone(BUZZER);
}

void setAlarm() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  tone(BUZZER, 2000);
}

void setup() {
  Serial.begin(115200);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  sensors.begin();
  setNormal();

  Serial.println();
  Serial.println("SMART RESTAURANT FOOD TEMPERATURE MONITOR");
  Serial.println("Prototype threshold: 5.0 C");
  Serial.println("-----------------------------------------");
}

void loop() {
  if (millis() - lastRead >= READ_INTERVAL_MS) {
    lastRead = millis();

    sensors.requestTemperatures();
    float temperatureC = sensors.getTempCByIndex(0);

    if (temperatureC == DEVICE_DISCONNECTED_C) {
      Serial.println("ERROR: DS18B20 sensor not detected!");
      setAlarm();
      return;
    }

    Serial.print("Storage temperature: ");
    Serial.print(temperatureC, 1);
    Serial.print(" C | Status: ");

    if (temperatureC > MAX_TEMP_C) {
      Serial.println("WARNING - TEMPERATURE TOO HIGH");
      setAlarm();
    } else {
      Serial.println("NORMAL");
      setNormal();
    }
  }
}
