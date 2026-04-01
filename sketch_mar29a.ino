#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Adafruit_BMP280.h>

#define DHTPIN 2
#define DHTTYPE DHT11
#define LCDADD 0x27

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(LCDADD, 16, 2);
Adafruit_BMP280 bmp;

void printlcd(char* text, uint8_t x, uint8_t y, int clear) {
  if (clear == 1) lcd.clear();
  lcd.setCursor(x, y);
  lcd.print(text);
}

void setup() {
  Serial.begin(9600);
  dht.begin();

  lcd.init();
  lcd.backlight();
  printlcd("Weather Monitor", 0, 0, 0);
  printlcd("AIDS-B", 0, 1, 0);
  delay(2000);
  printlcd("Team:", 0, 0, 1);
  printlcd("Oishik, Sandhya", 0, 1, 0);
  delay(2000);
  printlcd("Krish & Lakshay.", 0, 1, 1);
  delay(2000);
  lcd.clear();
}

void loop() {
  delay(2000);
  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temp) || isnan(humidity)) {
    Serial.println("Failed to read from DHT11!");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.println(" °C");
  lcd.setCursor(0, 1);
  lcd.print("Temp:");
  lcd.print(temp);
  lcd.print("C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");
  lcd.setCursor(0, 0);
  lcd.print("Humidity:");
  lcd.print(humidity);
  lcd.print("%");
}
