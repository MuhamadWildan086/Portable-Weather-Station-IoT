Portable Weather Station IoT
Proyek stasiun cuaca portabel berbasis IoT yang dapat memantau kondisi lingkungan secara real-time. Proyek ini merupakan bagian dari tugas akhir saya sebagai Sarjana Komputer.

Fitur Utama
- Monitoring suhu dan kelembapan udara.
- Integrasi dengan platform **Blynk** untuk pemantauan lewat smartphone.
- Sistem notifikasi jika ada perubahan cuaca ekstrem (opsional).

Komponen yang Digunakan
- **Microcontroller:** ESP32 / ESP8266 (Sesuaikan dengan punya lo)
- **Sensors:** DHT11/DHT22, MQ-135, dll.
- **Platform:** Blynk IoT Cloud.

Struktur Kode
- `LED_Blink.ino`: Tes koneksi dasar.
- `Pro1_Baca_3_Sensor.ino`: Program pembacaan sensor fisik.
- `Program2_Sensor_Blynk.ino`: Integrasi koneksi ke cloud.
- `Pro3_Weather_Monitoring_Sys`: Sistem utama monitoring cuaca.
