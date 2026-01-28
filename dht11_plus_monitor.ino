// DHT11
#include "DHT.h"
#define DHTPIN 2
#define DHTTYPE DHT11

// Monitor
#include   <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

DHT dht(DHTPIN, DHTTYPE);
float humi;
float tempC;
float tempF;

//OLED   define
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT   64 // OLED display height, in pixels
// Declaration for an SSD1306 display connected   to I2C (SDA, SCL pins)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT,   &Wire, -1);

void setup() {
  Serial.begin(9600);
  Serial.println(F("DHT11 Test!"));


  dht.begin();
}

void loop() {

  delay(2000);


  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float f = (dht.readTemperature() * (9/5) + 32);

  if (isnan(h) || isnan(t)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }

  float hic = dht.computeHeatIndex(t, h, false);

  Serial.print(F("Humidity: "));
  Serial.print(h);
  Serial.print(F(" %\t"));
  Serial.print(F("Temperature (C): "));
  Serial.print(t);
  Serial.print(F(" *C \t"));
  Serial.print(F("Temperature (F): "));
  Serial.print(f);
  Serial.print(F(" *F \t"));
  Serial.print(F("Heat Index: "));
  Serial.print(hic);
  Serial.println(F(" *C"));
}