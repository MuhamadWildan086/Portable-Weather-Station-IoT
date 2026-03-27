/*********************************************
  Program 1 : Baca 3 Sensor 
  Input     : Sensor LM35, DHT11 & BMP180
  Output    : LCD 2x16
  Chip      : NodeMCU V3
  ------------------------------------------
  Koneksi LM35   --> A0
  Koneksi dht11  --> D4
  BMP180 SCL     --> D1
  BMP180 SDA     --> D2
  LCD I2C SCL    --> D1
  LCD I2C SDA    --> D2
  IoT Weather Monitoring System dg 3 Sensor
  www.ardutech.com 
*********************************************/ 
#include <Adafruit_BMP085.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
#include <Adafruit_Sensor.h>
#include <DHT.h>

#define DHTTYPE DHT11
#define DHTPIN D4
#define LM35pin A0

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27,16,2);
Adafruit_BMP085 bmp;

int celsius;
float humi;

void setup() {
  Serial.begin(115200);
  dht.begin();
  lcd.init();  
  lcd.backlight();
  lcd.print("Cek koneksi BMP180");
  if (!bmp.begin()) {
    Serial.println("Could not find a valid BMP085 sensor, check wiring!");
    lcd.setCursor(0,1);
    lcd.print("ERROR!");
    while (1) {}
  }
  lcd.setCursor(0,1);
  lcd.print("OK!");
  delay(2000);
  lcd.clear();
  lcd.print("T:    P:");
  lcd.setCursor(0,1);
  lcd.print("H:    A:");
}

void loop() {
  celsius=((analogRead(LM35pin)/1024.0) * 3300)/10;
  Serial.print("Temperature = ");
  Serial.print(celsius);
  Serial.println(" C");
  lcd.setCursor(2,0);
  lcd.print(celsius);
  lcd.print("C");

  humi = dht.readHumidity();
  if (isnan(humi)) {
    Serial.println("Failed to read from DHT sensor!");
    lcd.setCursor(2,1);
    lcd.print("--");
    lcd.print("%");
  }
  else{
    Serial.print("Humidity = ");
    Serial.print(int(humi));
    Serial.println(" %");
    lcd.setCursor(2,1);
    lcd.print(int(humi));
    lcd.print("%");
  }
      
  Serial.print("Pressure = ");
  Serial.print(int(bmp.readPressure()/100.0F));
  Serial.println(" Pa");
  lcd.setCursor(8,0);
  lcd.print(int(bmp.readPressure()/100.0F));
  lcd.print("Pa  ");
    
  Serial.print("Altitude = ");
  Serial.print(int(bmp.readAltitude(101500)));
  Serial.println(" meters");
  lcd.setCursor(8,1);
  lcd.print(int(bmp.readAltitude(101500)));
  lcd.print("m  ");

  Serial.println();
  delay(2000);
}
