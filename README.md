# Kick Performance Monitoring System

Kick Performance Monitoring System adalah proyek berbasis ESP32 untuk mengukur performa tendangan pada bidang olahraga. Sistem ini menggunakan sensor HC-SR04 untuk mendeteksi gerakan kaki dan load cell dengan modul HX711 untuk membaca benturan pada target.

Data hasil tendangan seperti kecepatan, gaya, power, waktu, dan riwayat pengukuran ditampilkan melalui dashboard web yang dapat diakses menggunakan WiFi ESP32 tanpa koneksi internet.

## Fitur

- Deteksi kaki menggunakan sensor ultrasonik HC-SR04
- Pengukuran benturan menggunakan load cell dan HX711
- Komunikasi nirkabel antara ESP32 Slave dan ESP32 Master menggunakan ESP-NOW
- Dashboard web untuk menampilkan hasil tendangan
- Riwayat data tendangan
- Download data hasil pengukuran ke format CSV

## Komponen Utama

- ESP32 Master
- ESP32 Slave
- Sensor Ultrasonik HC-SR04
- Load Cell
- Modul HX711
- Buzzer
- Dashboard Web

## Tujuan

Proyek ini dibuat sebagai alat bantu pengukuran performa tendangan untuk kebutuhan pembelajaran, penelitian, dan pengembangan teknologi olahraga.

## Nama Sistem

**KickMeter — IoT-Based Kick Performance Monitoring System**
