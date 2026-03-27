/*********************************************
  Program 2 : Blynk IoT 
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
  Prototipe Stasiun cuaca portabel
  
*********************************************/ 
#define BLYNK_PRINT Serial 
 //---TEMPLATE ID
 //---TEMPLATE NAME
 //---TOKEN BLYNK 
#define BLYNK_TEMPLATE_ID "TMPL6OTsLX8v7"
#define BLYNK_TEMPLATE_NAME "Weather Monitoring System"
#define BLYNK_AUTH_TOKEN "b4Lb7hT2-_9C27oRKEEQhQVIDKljgPAe"

#include <BlynkSimpleEsp8266.h>
#include <Adafruit_BMP085.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
#include <Adafruit_Sensor.h>
#include <DHT.h>

#define DHTTYPE DHT11
#define DHTPIN D4
#define LM35pin A0

// ssid dan password hotspot anda
char ssid[] = "WellD";
char pass[] = "12345678";

char auth[] = BLYNK_AUTH_TOKEN;
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27,16,2);
Adafruit_BMP085 bmp;

int celsius;
float humi;

//------------program inisialisasi
void setup() {
  Serial.begin(115200);
  dht.begin();
  lcd.init();  
  lcd.backlight();
  lcd.print("Prototipe Stasiun");
  lcd.setCursor(0,1);
  lcd.print("Cuaca Portabel");
  delay(2000);
  lcd.clear();
  lcd.print("Cek koneksi BMP");
  if (!bmp.begin()) {
    Serial.println("Could not find a valid BMP085 sensor, check wiring!");
    lcd.setCursor(0,1);
    lcd.print("ERROR! Cek koneksi...");
    while (1) {}
  }
  lcd.setCursor(0,1);
  lcd.print("OK!");
  delay(2000);
  lcd.clear();
  Serial.println();
  Serial.println();
  lcd.print("Koneksi ke Blynk");
  lcd.setCursor(0,1);
  lcd.print("tunggu...");
  Blynk.begin(auth, ssid, pass);  
  lcd.setCursor(0,1);
  lcd.print("OK!      ");
  delay(2000);
  lcd.clear();
  lcd.print("T:    P:");
  lcd.setCursor(0,1);
  lcd.print("H:    A:");
}
//------------program utama
void loop() {
  Blynk.run();
  baca_suhu();
  baca_kelembaban();
  baca_tekanan();
  baca_ketinggian();
  Serial.println();
  delay(2000);
}
//----------------baca suhu LM35
void baca_suhu(){
  celsius=((analogRead(LM35pin)/1024.0) * 3300)/10;
  Serial.print("Temperature = ");
  Serial.print(celsius);
  Serial.println(" C");
  lcd.setCursor(2,0);
  lcd.print(celsius);
  lcd.print("C");
  Blynk.virtualWrite(V0, celsius); 
}
//----------------baca kelembaban DHT11
void baca_kelembaban(){
  humi = dht.readHumidity();
  if (isnan(humi)) {
    Serial.println("Failed to read from DHT sensor!");
    lcd.setCursor(2,1);
    lcd.print("--");
    lcd.print("%");
    Blynk.virtualWrite(V1, 0); 
  }
  else{
    Serial.print("Humidity = ");
    Serial.print(int(humi));
    Serial.println(" %");
    lcd.setCursor(2,1);
    lcd.print(int(humi));
    lcd.print("%");
    Blynk.virtualWrite(V1, humi); 
  }
}
//----------------baca pressure Sensor BMP180
void baca_tekanan(){
  Serial.print("Pressure = ");
  Serial.print(int(bmp.readPressure()/100.0F));
  Serial.println(" Pa");
  lcd.setCursor(8,0);
  lcd.print(int(bmp.readPressure()/100.0F));
  lcd.print("Pa  ");
  Blynk.virtualWrite(V2, int(bmp.readPressure()/100.0F)); 
}
//----------------baca altittude Sensor BMP180
void baca_ketinggian(){
  Serial.print("Altitude = ");
  Serial.print(int(bmp.readAltitude(101500)));
  Serial.println(" meters");
  lcd.setCursor(8,1);
  lcd.print(int(bmp.readAltitude(101500)));
  lcd.print("m  ");
  Blynk.virtualWrite(V3, int(bmp.readAltitude(101500)));
}
//------------------end-----------------