/*
  PERFORMANCE COMMAND — ESP32 Slave v2.4
  Update:
  - Konfirmasi deteksi kaki: nearCount harus >= DETECT_CONFIRM_COUNT
    sebelum dianggap valid (anti false trigger HC-SR04)
  - Buzzer on GPIO 4: menyala 1 detik non-blocking saat kaki valid terdeteksi
*/

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

// ================= PIN HC-SR04 =================
static constexpr uint8_t PIN_TRIG = 25;
static constexpr uint8_t PIN_ECHO = 32;
static constexpr uint8_t Buzzer   = 4;

// ================= WIFI / ESP-NOW =================
static constexpr uint8_t WIFI_CHANNEL = 1;

/*
  GANTI INI DENGAN MAC MASTER.

  Dari Serial Monitor Master, akan muncul:
  [WiFi] STA MAC : xx:xx:xx:xx:xx:xx
  [WiFi] AP MAC  : xx:xx:xx:xx:xx:xx

  Coba pakai STA MAC dulu.
  Kalau gagal, coba AP MAC.
*/
static uint8_t MASTER_MAC[] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

// ================= DETECTION CONFIG =================
static constexpr float         FOOT_NEAR_CM        = 10.0f;
static constexpr unsigned long DEBOUNCE_MS          = 1500UL;
static constexpr unsigned long BUZZER_ON_MS         = 150UL;
static constexpr uint8_t       DETECT_CONFIRM_COUNT = 3;     // Minimal pembacaan dekat berturut-turut

// ================= DATA STRUCT =================
struct SlavePacket {
  uint8_t msgType;
  uint8_t kickCount;
};

// ================= STATE =================
bool          gFootNear      = false;
uint8_t       gKickCount     = 0;
unsigned long gLastSendMs    = 0;

volatile bool gSendDone      = false;
volatile bool gSendSuccess   = false;

bool          gBuzzerOn      = false;
unsigned long gBuzzerStartMs = 0;

uint8_t       nearCount      = 0;   // Akumulator konfirmasi pembacaan dekat

// ================= PROTOTYPE =================
float measureDistanceCm();
void  sendStart();
void  onDataSent(const uint8_t* mac, esp_now_send_status_t status);

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("╔══════════════════════════════════════╗");
  Serial.println("║ PERFORMANCE COMMAND SLAVE v2.4       ║");
  Serial.println("╚══════════════════════════════════════╝");

  // ---------- HC-SR04 ----------
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  digitalWrite(PIN_TRIG, LOW);

  Serial.println("[ULTRASONIC] HC-SR04 siap.");

  // ---------- BUZZER ----------
  pinMode(Buzzer, OUTPUT);
  digitalWrite(Buzzer, HIGH);
  delay(500);
  digitalWrite(Buzzer, LOW);

  Serial.println("[BUZZER] Buzzer siap.");

  // ---------- WIFI ----------
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);

  Serial.print("[WiFi] Slave MAC : ");
  Serial.println(WiFi.macAddress());

  Serial.print("[WiFi] Channel   : ");
  Serial.println(WIFI_CHANNEL);

  // ---------- ESP-NOW ----------
  if (esp_now_init() != ESP_OK) {
    Serial.println("[ESP-NOW] GAGAL init!");
    while (true) { delay(1000); }
  }

  esp_now_register_send_cb(onDataSent);

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, MASTER_MAC, 6);
  peer.channel = WIFI_CHANNEL;
  peer.encrypt = false;

  if (esp_now_add_peer(&peer) != ESP_OK) {
    Serial.println("[ESP-NOW] Gagal daftarkan Master!");
  } else {
    Serial.println("[ESP-NOW] Master terdaftar sebagai peer.");
  }

  Serial.println("─────────────────────────────────────");
  Serial.printf("[CONFIG] FOOT_NEAR     : %.1f cm\n", FOOT_NEAR_CM);
  Serial.printf("[CONFIG] Confirm count : %d x\n",    DETECT_CONFIRM_COUNT);
  Serial.printf("[CONFIG] Debounce      : %lu ms\n",  DEBOUNCE_MS);
  Serial.printf("[CONFIG] Buzzer dur    : %lu ms\n",  BUZZER_ON_MS);
  Serial.println("[READY] Menunggu kaki...");
  Serial.println("─────────────────────────────────────");
}

// ================= LOOP =================
void loop() {
  unsigned long now    = millis();
  float         distCm = measureDistanceCm();

  // ── [1] BUZZER TIMER (non-blocking) ──────────────────────────────────────
  // Matikan buzzer otomatis setelah BUZZER_ON_MS tanpa blocking loop
  if (gBuzzerOn && (now - gBuzzerStartMs >= BUZZER_ON_MS)) {
    digitalWrite(Buzzer, LOW);
    gBuzzerOn = false;
    Serial.println("[BUZZER] Buzzer mati (timer habis).");
  }

  // ── [2] VALIDASI PEMBACAAN SENSOR ────────────────────────────────────────
  bool validReading = distCm >= 2.0f && distCm <= 400.0f;

  if (validReading) {

    // ── [3] AKUMULASI / RESET nearCount ──────────────────────────────────
    if (distCm <= FOOT_NEAR_CM) {
      // Pembacaan dekat: naikkan counter, batasi di DETECT_CONFIRM_COUNT
      // agar tidak overflow jika kaki terus diam
      if (nearCount < DETECT_CONFIRM_COUNT) {
        nearCount++;
        Serial.printf("[CONFIRM] nearCount: %d / %d  (%.1f cm)\n",
                      nearCount, DETECT_CONFIRM_COUNT, distCm);
      }
    } else {
      // Pembacaan jauh: reset counter
      if (nearCount > 0) {
        nearCount = 0;
        Serial.println("[CONFIRM] nearCount reset (pembacaan jauh).");
      }
    }

    // ── [4] DETEKSI KAKI MASUK (konfirmasi terpenuhi) ────────────────────
    if (!gFootNear && nearCount >= DETECT_CONFIRM_COUNT) {
      gFootNear = true;

      // Nyalakan buzzer selama BUZZER_ON_MS
      digitalWrite(Buzzer, HIGH);
      gBuzzerOn      = true;
      gBuzzerStartMs = now;

      Serial.printf("[DETECT] Kaki VALID terdeteksi! (%.1f cm) — Buzzer ON\n", distCm);
    }

    // ── [5] DETEKSI KAKI KELUAR ───────────────────────────────────────────
    // nearCount sudah di-reset ke 0 di blok atas saat distCm > FOOT_NEAR_CM,
    // jadi cukup cek nearCount == 0 && gFootNear untuk transisi keluar
    if (gFootNear && nearCount == 0) {
      gFootNear = false;

      // Kirim START ke master dengan debounce
      if ((now - gLastSendMs) >= DEBOUNCE_MS) {
        gKickCount++;
        gLastSendMs = now;

        Serial.printf("[START] Kaki pergi! Kirim START #%d\n", gKickCount);
        sendStart();
      } else {
        Serial.println("[DEBOUNCE] Diabaikan.");
      }
    }
  }

  // ── [6] CEK HASIL KIRIM ESP-NOW ──────────────────────────────────────────
  if (gSendDone) {
    noInterrupts();
    bool success = gSendSuccess;
    gSendDone    = false;
    interrupts();

    if (success) {
      Serial.println("[ESP-NOW] START terkirim.");
    } else {
      Serial.println("[ESP-NOW] GAGAL terkirim.");
    }
  }

  delay(15);
}

// ================= HC-SR04 =================
float measureDistanceCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(PIN_TRIG, LOW);

  long duration = pulseIn(PIN_ECHO, HIGH, 25000UL);

  if (duration == 0) return 999.0f;

  return (duration * 0.0343f) / 2.0f;
}

// ================= SEND ESP-NOW =================
void sendStart() {
  SlavePacket pkt;
  pkt.msgType   = 1;
  pkt.kickCount = gKickCount;

  esp_err_t res = esp_now_send(MASTER_MAC, (uint8_t*)&pkt, sizeof(pkt));

  if (res != ESP_OK) {
    Serial.printf("[ESP-NOW] esp_now_send error: %d\n", res);
  }
}

// ================= SEND CALLBACK =================
// Jangan Serial.print di callback
void onDataSent(const uint8_t* mac, esp_now_send_status_t status) {
  gSendSuccess = status == ESP_NOW_SEND_SUCCESS;
  gSendDone    = true;
}