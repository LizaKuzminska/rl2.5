#include <OneWire.h>
#include <DallasTemperature.h>
// Бібліотеки для DS18B20 (температура по OneWire)

#include <Wire.h>
#include <Adafruit_BMP280.h>
// Бібліотеки для BMP280 (I2C)

// ---------------- DS18B20 ----------------

#define ONE_WIRE_BUS 4
// Пін для шини OneWire

OneWire oneWire(ONE_WIRE_BUS);
// Ініціалізація OneWire

DallasTemperature tempSensor(&oneWire);
// Об'єкт для роботи з датчиком температури


// ---------------- BMP280 ----------------

Adafruit_BMP280 bmp;
// Об'єкт датчика температури і тиску


// ---------------- ФОТОРЕЗИСТОР ----------------

#define LDR_PIN 34
// Аналоговий пін для LDR


void setup() {

  Serial.begin(115200);

  // ---------- DS18B20 ----------
  tempSensor.begin();
  // Запуск датчика


  // ---------- BMP280 ----------
  if (!bmp.begin(0x76)) { 
    // Адреса I2C (може бути 0x76 або 0x77)

    Serial.println("BMP280 не знайдено!");
    while (1);
    // Якщо датчик не знайдено — зависаємо
  }

  Serial.println("Система запущена");
}


void loop() {

  // ---------- DS18B20 ----------

  tempSensor.requestTemperatures();
  // Команда: "виміряти температуру"

  float tempC = tempSensor.getTempCByIndex(0);
  // Беремо температуру першого датчика (індекс 0)


  // ---------- BMP280 ----------

  float pressure = bmp.readPressure() / 100.0F;
  // Тиск у hPa (бо датчик дає в Pa)

  float tempBMP = bmp.readTemperature();
  // Температура з BMP280


  // ---------- LDR ----------

  int light = analogRead(LDR_PIN);
  // Зчитуємо освітлення (0–4095)


  // ---------- ВИВІД ----------

  Serial.println("----- Дані -----");

  Serial.print("DS18B20 Температура: ");
  Serial.print(tempC);
  Serial.println(" °C");

  Serial.print("BMP280 Температура: ");
  Serial.print(tempBMP);
  Serial.println(" °C");

  Serial.print("Тиск: ");
  Serial.print(pressure);
  Serial.println(" hPa");

  Serial.print("Освітленість (ADC): ");
  Serial.println(light);

  delay(2000);
  // Оновлення кожні 2 секунди
}
