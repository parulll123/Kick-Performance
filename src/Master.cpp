/*
  PERFORMANCE COMMAND — ESP32 Master v3.1 REVISED
  Fix:
  - ESP-NOW + WebServer lebih stabil
  - Callback ESP-NOW dibuat ringan
  - WiFi channel dikunci
  - Reset reason debug
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <HX711.h>
#include <esp_now.h>
#include "Dashboard.h"
#include "esp_system.h"
#include "FS.h"
#include <LittleFS.h>

// ================= WIFI =================
static const char *WIFI_SSID = "PERFORMANCE_COMMAND";
static const char *WIFI_PASS = "12345678";
static constexpr uint8_t WIFI_CHANNEL = 1;

// ================= HX711 =================
static constexpr uint8_t PIN_DOUT = 26;
static constexpr uint8_t PIN_SCK = 14;
static constexpr uint8_t Buzzer = 2;

static constexpr float CALIBRATION_FACTOR = 1.7189f;

// ================= KICK CONFIG =================
static constexpr float KICK_DIST_M = 0.50f;
static constexpr float IMPACT_THRESHOLD_KG = 0.5f;
static constexpr unsigned long SW_TIMEOUT_MS = 3000UL;
static constexpr uint8_t MAX_RESULTS = 20;

// ================= DATA STRUCT =================
struct SlavePacket
{
  uint8_t msgType; // 1 = START
  uint8_t kickCount;
};

struct KickResult
{
  uint8_t num;
  float weightKg;
  float elapsedSec;
  float speedMs;
  float power;
};

// ================= OBJECT =================
HX711 scale;
WebServer server(80);

// ================= STATE =================
enum MasterState
{
  STANDBY,
  TIMING
};

MasterState gState = STANDBY;

unsigned long gSwStartMs = 0;
float gPeakImpact = 0.0f;
uint8_t gKickNum = 0;

KickResult gResults[MAX_RESULTS];
uint8_t gResultCount = 0;

// Flag dari callback ESP-NOW
volatile bool gStartReceived = false;
volatile uint8_t gLastSlaveKickCount = 0;

// ================= PROTOTYPE =================
float readScaleKg();
void finalizeKick(float elapsedSec, float peakKg);
void buildResultsJson(char *buf, size_t bufLen);

void handleRoot();
void handleApiResults();
void handleApiTare();
void handleNotFound();

void onDataReceived(const uint8_t *mac, const uint8_t *data, int len);
// void printResetReason() {
//   esp_reset_reason_t reason = esp_reset_reason();

//   Serial.print("[RESET] Reason: ");

//   switch (reason) {
//     case ESP_RST_POWERON:   Serial.println("Power ON"); break;
//     case ESP_RST_EXT:       Serial.println("External Reset"); break;
//     case ESP_RST_SW:        Serial.println("Software Reset"); break;
//     case ESP_RST_PANIC:     Serial.println("Exception/Panic"); break;
//     case ESP_RST_INT_WDT:   Serial.println("Interrupt Watchdog"); break;
//     case ESP_RST_TASK_WDT:  Serial.println("Task Watchdog"); break;
//     case ESP_RST_WDT:       Serial.println("Other Watchdog"); break;
//     case ESP_RST_DEEPSLEEP: Serial.println("Wake From Deep Sleep"); break;
//     case ESP_RST_BROWNOUT:  Serial.println("Brownout"); break;
//     case ESP_RST_SDIO:      Serial.println("SDIO Reset"); break;
//     default:                Serial.println("Unknown"); break;
//   }
// }

// ================= SETUP =================
void setup()
{
  Serial.begin(115200);
  delay(500);
  pinMode(Buzzer, OUTPUT);

  digitalWrite(Buzzer, HIGH);
  delay(1000);
  digitalWrite(Buzzer, LOW);

  Serial.println();
  Serial.println("╔══════════════════════════════════════╗");
  Serial.println("║ PERFORMANCE COMMAND MASTER v3.1      ║");
  Serial.println("╚══════════════════════════════════════╝");

  Serial.print("[RESET] Reason: ");
  //   Serial.println(ESP.getResetReason());

  // ---------- HX711 ----------
  Serial.print("[HX711] Init... ");
  scale.begin(PIN_DOUT, PIN_SCK);

  if (!scale.is_ready())
  {
    Serial.println("GAGAL! Cek wiring HX711.");
  }
  else
  {
    scale.set_scale(CALIBRATION_FACTOR);
    scale.tare();
    Serial.println("OK. Tare selesai.");
  }

  // ---------- WIFI ----------
  // AP_STA lebih aman untuk kombinasi WebServer AP + ESP-NOW
  WiFi.mode(WIFI_AP_STA);
  delay(100);

  bool apOK = WiFi.softAP(WIFI_SSID, WIFI_PASS, WIFI_CHANNEL);

  if (apOK)
  {
    Serial.println("[WiFi] Access Point aktif.");
  }
  else
  {
    Serial.println("[WiFi] GAGAL membuat Access Point!");
  }

  Serial.print("[WiFi] AP SSID      : ");
  Serial.println(WIFI_SSID);

  Serial.print("[WiFi] AP IP        : ");
  Serial.println(WiFi.softAPIP());

  Serial.print("[WiFi] AP MAC       : ");
  Serial.println(WiFi.softAPmacAddress());

  Serial.print("[WiFi] STA MAC      : ");
  Serial.println(WiFi.macAddress());

  Serial.print("[WiFi] Channel      : ");
  Serial.println(WIFI_CHANNEL);

  /*
    PENTING:
    Untuk Slave, coba gunakan STA MAC terlebih dahulu.
    Jika tidak terkirim, coba AP MAC.
  */

  // ---------- ESP-NOW ----------
  if (esp_now_init() != ESP_OK)
  {
    Serial.println("[ESP-NOW] GAGAL init!");
  }
  else
  {
    esp_now_register_recv_cb(onDataReceived);
    Serial.println("[ESP-NOW] Siap menerima data.");
  }

  // ---------- HTTP ----------
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/results", HTTP_GET, handleApiResults);
  server.on("/api/tare", HTTP_GET, handleApiTare);
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("[HTTP] WebServer berjalan.");

  Serial.println("─────────────────────────────────────");
  Serial.printf("[CFG] Jarak tendangan  : %.2f m\n", KICK_DIST_M);
  Serial.printf("[CFG] Impact threshold : %.1f kg\n", IMPACT_THRESHOLD_KG);
  Serial.printf("[CFG] Timeout          : %lu ms\n", SW_TIMEOUT_MS);
  Serial.println("[READY] Menunggu sinyal START dari Slave...");
  Serial.println("─────────────────────────────────────");
}

// ================= LOOP =================
void loop()
{
  server.handleClient();

  // Proses flag dari ESP-NOW callback di loop utama
  if (gStartReceived)
  {
    noInterrupts();
    gStartReceived = false;
    uint8_t slaveKick = gLastSlaveKickCount;
    interrupts();

    Serial.printf("[ESP-NOW] START diterima dari Slave | Ref #%d\n", slaveKick);

    if (gState == STANDBY)
    {
      gState = TIMING;
      gSwStartMs = millis();
      gPeakImpact = 0.0f;

      Serial.println("[SW] ▶ Stopwatch MULAI.");
    }
    else
    {
      Serial.println("[SW] START diabaikan, masih TIMING.");
    }
  }

  // State timing
  if (gState == TIMING)
  {
    unsigned long now = millis();
    unsigned long elapsed = now - gSwStartMs;

    if (scale.is_ready())
    {
      float kg = readScaleKg();

      if (kg > gPeakImpact)
      {
        gPeakImpact = kg;
      }

      if (kg >= IMPACT_THRESHOLD_KG)
      {
        float elapsedSec = elapsed / 1000.0f;

        Serial.printf("[SW] ■ Impact! t=%.3fs | peak=%.3fkg\n",
                      elapsedSec, gPeakImpact);

        finalizeKick(elapsedSec, gPeakImpact);
        gState = STANDBY;
      }
    }

    if (elapsed >= SW_TIMEOUT_MS)
    {
      Serial.println("[SW] ✗ Timeout. Kembali standby.");
      gState = STANDBY;
    }
  }

  // Serial command
  if (Serial.available())
  {
    char cmd = (char)Serial.read();

    if (cmd == 't' || cmd == 'T')
    {
      scale.tare();
      gResultCount = 0;
      gKickNum = 0;
      gState = STANDBY;
      gStartReceived = false;

      Serial.println("[TARE] Selesai. Semua hasil dihapus.");
    }

    else if (cmd == 'c' || cmd == 'C')
    {
      if (scale.is_ready())
      {
        scale.set_scale();
        float raw = scale.get_units(10);
        scale.set_scale(CALIBRATION_FACTOR);

        Serial.printf("[CAL] Raw=%.0f | Factor 1kg=%.3f\n",
                      raw, raw / 1000.0f);
      }
    }
  }
}

// ================= HX711 =================
float readScaleKg()
{
  float raw = scale.get_units(1);
  float kg = raw / 1000.0f;

  if (kg < 0.0f)
    kg = 0.0f;
  return kg;
}

// ================= SAVE RESULT =================
void finalizeKick(float elapsedSec, float peakKg)
{
  if (elapsedSec <= 0.001f || peakKg <= 0.0f)
    return;

  gKickNum++;

  float speedMs = KICK_DIST_M / elapsedSec;
  float power = peakKg * speedMs;

  KickResult r;
  r.num = gKickNum;
  r.weightKg = peakKg;
  r.elapsedSec = elapsedSec;
  r.speedMs = speedMs;
  r.power = power;

  if (gResultCount < MAX_RESULTS)
  {
    gResults[gResultCount++] = r;
  }
  else
  {
    for (uint8_t i = 0; i < MAX_RESULTS - 1; i++)
    {
      gResults[i] = gResults[i + 1];
    }
    gResults[MAX_RESULTS - 1] = r;
  }

  Serial.printf("[#%d] Berat=%.3fkg | t=%.3fs | Speed=%.2fm/s | Power=%.2f kg.m/s\n",
                r.num,
                r.weightKg,
                r.elapsedSec,
                r.speedMs,
                r.power);
}

// ================= JSON =================
void buildResultsJson(char *buf, size_t bufLen)
{
  int off = 0;

  off += snprintf(buf + off, bufLen - off,
                  "{\"count\":%d,\"results\":[", gResultCount);

  for (uint8_t i = 0; i < gResultCount; i++)
  {
    KickResult &r = gResults[i];

    off += snprintf(buf + off, bufLen - off,
                    "%s{\"num\":%d,\"weight\":%.3f,\"time\":%.3f,\"speed\":%.2f,\"power\":%.2f}",
                    i > 0 ? "," : "",
                    r.num,
                    r.weightKg,
                    r.elapsedSec,
                    r.speedMs,
                    r.power);
  }

  snprintf(buf + off, bufLen - off, "]}");
}

// ================= ESP-NOW CALLBACK =================
// JANGAN Serial.print di callback
// JANGAN akses WebServer di callback
// JANGAN proses berat di callback
void onDataReceived(const uint8_t *mac, const uint8_t *data, int len)
{
  if (len < (int)sizeof(SlavePacket))
    return;

  SlavePacket pkt;
  memcpy(&pkt, data, sizeof(pkt));

  if (pkt.msgType == 1)
  {
    gLastSlaveKickCount = pkt.kickCount;
    gStartReceived = true;
  }
}

// ================= HTTP HANDLER =================
void handleRoot()
{
  server.send_P(200, "text/html; charset=utf-8", DASHBOARD_HTML);
}

void handleApiResults()
{
  static char buf[MAX_RESULTS * 120 + 80];

  buildResultsJson(buf, sizeof(buf));

  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Cache-Control", "no-cache");
  server.send(200, "application/json", buf);
}

void handleApiTare()
{
  scale.tare();

  gResultCount = 0;
  gKickNum = 0;
  gState = STANDBY;
  gStartReceived = false;

  Serial.println("[TARE] Reset via web.");

  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleNotFound()
{
  server.send(404, "text/plain", "404 Not Found");
}