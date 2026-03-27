/***************************************
 * LED Blink 
 * Board  : NodeMCU ESP8266 V3
 * Input  : -
 * Output : LED (D4)
 * Starter IoT Weather Monitoring System dg 3 Sensor
 * www.ardutech.com
 ****************************************/
void setup() {
  pinMode(D4, OUTPUT);
}

void loop() {
  digitalWrite(D4, HIGH); // LED on 
  delay(1000);            // tunggu 1 detik
  digitalWrite(D4, LOW);  // LED off 
  delay(1000);            // tunggu 1 detik
}