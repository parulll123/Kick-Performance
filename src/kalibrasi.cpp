#include <Arduino.h>
#include <HX711.h>

#define PIN_DOUT 26
#define PIN_SCK 14

HX711 scale;
float factor = 1.0;

void setup()
{
    Serial.begin(115200);
    delay(300);

    Serial.println("\n===============================================");
    Serial.println("   KODE KALIBRASI LOAD CELL HX711 (REVISED)   ");
    Serial.println("===============================================");
    Serial.println("Perintah via Serial Monitor:");
    Serial.println("  t  → Tare (Nol-kan timbangan saat kosong)");
    Serial.println("  c  → Hitung Faktor Kalibrasi Otomatis (Dengan Beban)");
    Serial.println("  +  → Naikkan factor +10 (Mengecilkan Nilai Hasil)");
    Serial.println("  -  → Turunkan factor -10 (Membesarkan Nilai Hasil)");
    Serial.println("===============================================\n");

    scale.begin(PIN_DOUT, PIN_SCK);

    int retry = 0;
    while (!scale.is_ready() && retry < 30)
    {
        Serial.print(".");
        delay(200);
        retry++;
    }
    Serial.println();

    if (!scale.is_ready())
    {
        Serial.println("ERROR: HX711 tidak terdeteksi! Periksa kabel/solderan.");
        while (true)
            delay(1000);
    }

    Serial.println("HX711 terdeteksi ✓");
    Serial.println("Langkah 1: Kosongkan load cell, lalu kirim 't' untuk Tare.\n");

    scale.set_scale(1.0); // Mulai dengan skala 1.0
}

void loop()
{
    // Pembacaan otomatis setiap 1 detik
    static unsigned long lastPrint = 0;
    if (millis() - lastPrint >= 1000)
    {
        lastPrint = millis();

        if (scale.is_ready())
        {
            long raw = scale.get_value(5);     // Raw ADC murni dari IC (tanpa pengaruh tare/scale)
            float result = scale.get_units(5); // Hasil akhir: (Raw - Tare) / Factor

            Serial.printf("RAW ADC: %10ld  |  Hasil: %8.2f g  |  Factor: %.4f\n",
                          raw, result, factor);
        }
    }

    // Membaca perintah dari Serial Monitor
    if (Serial.available())
    {
        char cmd = Serial.read();
        delay(10); // Memberi waktu data serial masuk sepenuhnya

        switch (cmd)
        {
        case 't':
        case 'T':
            scale.tare(20); // Ambil 20 sampel untuk nilai nol yang stabil
            Serial.println("\n>>> [TARE DONE] Timbangan diset ke 0.00 g ✓\n");
            break;

        case 'c':
        case 'C':
        {
            Serial.println("\n──────────────────────────────────────────────────────");
            Serial.println(">>> Memulai Proses Kalibrasi Otomatis...");
            Serial.println("Masukkan BERAT BEBAN AKTUAL (dalam gram) yang ada di timbangan, lalu tekan Enter:");

            // 1. TAMBAHKAN KODE INI UNTUK MEMBERSIHKAN SISA "ENTER" DARI HURUF 'C'
            while (Serial.available())
            {
                Serial.read();
            }

            // 2. Menunggu user mengetik nilai berat di serial monitor
            while (!Serial.available())
            {
                delay(10);
            }
            float berat_aktual = Serial.parseFloat();

            if (berat_aktual <= 0)
            {
                Serial.println("ERROR: Berat tidak valid!");
                Serial.println("──────────────────────────────────────────────────────\n");
                break;
            }

            // Membaca delta raw value (nilai beban yang sudah dikurangi tare)
            scale.set_scale(1.0);
            float raw_delta = scale.get_units(20);

            // Menghitung faktor kalibrasi baru
            factor = raw_delta / berat_aktual;
            scale.set_scale(factor);

            Serial.printf(" Hasil Pembacaan Delta Raw : %.0f\n", raw_delta);
            Serial.printf(" Berat Beban Referensi     : %.2f g\n", berat_aktual);
            Serial.printf(" FAKTOR KALIBRASI BARU     : %.4f\n", factor);
            Serial.println(">>> Kalibrasi berhasil diterapkan secara otomatis! ✓");
            Serial.println("──────────────────────────────────────────────────────\n");
            break;
        }

        case '+':
            factor += 10.0f;
            scale.set_scale(factor);
            Serial.printf(">>> Factor dinaikkan menjadi: %.4f\n\n", factor);
            break;

        case '-':
            factor -= 10.0f; // Batasan < 1.0f dihapus karena factor bisa bernilai negatif
            scale.set_scale(factor);
            Serial.printf(">>> Factor diturunkan menjadi: %.4f\n\n", factor);
            break;

        default:
            break;
        }

        // Bersihkan sisa buffer serial
        while (Serial.available())
            Serial.read();
    }
}