/*********************************************
  Program 3 : Weather Monitoring System dg 3 Sensor Telegram 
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
  PROTOTOTIPE STASIUN CUACA PORTABEL
*********************************************/ 
#include <Adafruit_BMP085.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <FastBot.h>

// token Telegram BOT
#define BOT_TOKEN "8135021958:AAH5rWryvS3yJkEj2YW3Wps1ftsz7BPBbxc"
#define CHAT_ID "1050642765"
// WiFi/Hotspot dan  Password
#define WIFI_SSID "WellD"
#define WIFI_PASS "12345678"

#define DHTTYPE DHT11
#define DHTPIN D4
#define LM35pin A0

FastBot bot(BOT_TOKEN);
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27,16,2);
Adafruit_BMP085 bmp;  

int celsius, pressure, altitude, humiInt;
float humi;

//=================================================
void newMsg(FB_msg& msg) {
  if (msg.text == "Cek") {
    lcd.clear();
    lcd.print("pesan masuk:");
    lcd.print(msg.text);
    lcd.setCursor(0,1);
    lcd.print("baca data sensor");
    delay(1000); 
    baca_Temp();
    baca_Humi();
    baca_bmp();  
    Serial.println("------>Kirim data sensor ke telegram"); 
    String data_sensor = "Nilai pembacaan sensor :\n"; 
    data_sensor += "- Temperature = "+String(celsius)+" C\n";  
    data_sensor += "- Humidity = "+String(humiInt) +" %\n";      
    data_sensor += "- Pressure = "+String(pressure)+" Pa\n";    
    data_sensor += "- Altitude = "+String(altitude)+" m\n\n";  
    data_sensor += "request data sensor klik tombol Cek\n";
    bot.sendMessage(data_sensor);
    delay(1000);
    lcd.setCursor(0,1);
    lcd.print("kirim data....  ");
  }
  else if (msg.text == "/start") {    
    lcd.clear();
    lcd.print("pesan masuk");
    lcd.setCursor(0,1);
    lcd.print(msg.text);          
    String welcome = "Prototipe Stasiun Cuaca Portabel\n\n";    
    welcome += "request data sensor klik tombol Cek\n";
    bot.sendMessage(welcome);
    delay(2000);
  }
  else{    
    lcd.clear();
    lcd.print("Format Salah!");
    lcd.setCursor(0,1);
    lcd.print(msg.text);
    bot.sendMessage("Format Salah!");
    delay(2000);
  }
}
//=================================================
void setup() {
  dht.begin();
  lcd.init();  
  lcd.backlight();
  lcd.print("Weather System");
  lcd.setCursor(0,1);
  lcd.print("dg NodeMCU V3");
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
  lcd.print("Connect to WiFi");
  lcd.setCursor(0,1);
  lcd.print("waiting...");
  connectWiFi();
  bot.setChatID(CHAT_ID);
  bot.attach(newMsg);   
  String welcome = "Prototipe Stasiun Cuaca Portabel\n\n";    
  welcome += "request data sensor klik tombol Cek\n";
  bot.sendMessage(welcome);
  bot.showMenu("Cek"); 
}
//=================================================
void loop() {
  bot.tick(); 
  baca_Temp();
  baca_Humi();
  baca_bmp();
  lcd.clear();
  lcd.print("T:"); lcd.print(celsius); lcd.print("C");
  lcd.setCursor(6,0);
  lcd.print("P:"); lcd.print(pressure); lcd.print("Pa  ");
  lcd.setCursor(0,1);
  lcd.print("H:"); lcd.print(humiInt); lcd.print("%");
  lcd.setCursor(6,1);
  lcd.print("A:"); lcd.print(altitude); lcd.print("m  ");
  delay(1000);
}

//====================================
void baca_Temp() {
  celsius=((analogRead(LM35pin)/1024.0) * 3300)/10;
  Serial.print("Temperature = ");
  Serial.print(celsius);
  Serial.println(" C");
}

//===================================
void baca_Humi() {
  humi = dht.readHumidity();
  if (isnan(humi)) {
    Serial.println("Humidity = ");
    Serial.print("-- %");
    humiInt=0;
  }
  else{
    humiInt=humi;
    Serial.print("Humidity = ");
    Serial.print(humiInt);
    Serial.println(" %");
  }
}

//======================================
void baca_bmp() {
  pressure = bmp.readPressure()/100.0F;
  Serial.print("Pressure = ");
  Serial.print(pressure);
  Serial.println(" Pa");
    
  altitude = bmp.readAltitude(101500);
  Serial.print("Altitude = ");
  Serial.print(altitude);
  Serial.println(" meters");
}

//======================================
void connectWiFi() {
  delay(2000);
  Serial.begin(115200);
  Serial.println();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() > 15000) ESP.restart();
  }
  Serial.println("Connected to "); 
  Serial.println(WIFI_SSID);  
  lcd.setCursor(0,1);
  lcd.print("Connected!  ");
}
