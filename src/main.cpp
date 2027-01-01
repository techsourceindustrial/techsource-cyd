// TechSource CYD — original home dashboard firmware for the CYD board
// (ESP32 + ILI9341 display). Written from scratch by TechSource.
// MIT License, Copyright (c) 2027 TechSource.
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <TFT_eSPI.h>
#include <RF24.h>
#include <time.h>
#if __has_include("config.h")
#include "config.h"
#else
#include "config.example.h"
#endif

static TFT_eSPI tft;
static RF24 radio(4, 5);            // CE, CSN for an optional nRF24L01 module
static bool radioOk = false;
static String lteLine = "LTE: waiting for scanner data on USB serial";
static uint32_t lastRefresh = 0;

static String httpGet(const String& url, int timeoutMs = 2500) {
  if (WiFi.status() != WL_CONNECTED) return "";
  HTTPClient http;
  http.setConnectTimeout(timeoutMs);
  http.setTimeout(timeoutMs);
  if (!http.begin(url)) return "";
  int code = http.GET();
  String body = (code == 200) ? http.getString() : "";
  http.end();
  return body;
}

static bool pcOnline() { return httpGet(PC_METRICS_URL).length() > 0; }
static bool helperOnline() { return httpGet(HELPER_URL).length() > 0; }

static void powerOnPc() {
  if (WiFi.status() != WL_CONNECTED) return;
  HTTPClient http;
  http.begin(String("https://ntfy.sh/") + NTFY_TOPIC);
  http.addHeader("Content-Type", "text/plain");
  http.POST(String(CMD_SECRET));
  http.end();
}

static String weatherSummary() {
  String url = String("https://api.open-meteo.com/v1/forecast?latitude=") + WX_LAT +
               "&longitude=" + WX_LON + "&current=temperature_2m,weather_code";
  String j = httpGet(url, 4000);
  int t = j.indexOf("\"temperature_2m\":");
  if (t < 0) return "Weather: unavailable";
  return "Temp: " + j.substring(t + 17, j.indexOf(",", t)) + " C";
}

static String clockSummary() {
  struct tm tmv;
  if (!getLocalTime(&tmv, 100)) return "Clock: syncing";
  char buf[32];
  strftime(buf, sizeof(buf), "%H:%M  %d.%m.%Y", &tmv);
  return String(buf);
}

static int nrf24Scan() {
  if (!radioOk) return -1;
  int hits = 0;
  for (int ch = 0; ch < 126; ch += 2) {
    radio.setChannel(ch);
    radio.startListening();
    delay(2);
    if (radio.testRPD()) hits++;
    radio.stopListening();
  }
  return hits;
}

static void draw() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 8);
  tft.println("TechSource CYD");
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setCursor(10, 42);  tft.println(clockSummary());
  tft.setCursor(10, 60);  tft.println(weatherSummary());
  tft.setCursor(10, 84);  tft.printf("PC:     %s", pcOnline() ? "ONLINE" : "offline");
  tft.setCursor(10, 100); tft.printf("Helper: %s", helperOnline() ? "ONLINE" : "offline");
  int hits = nrf24Scan();
  tft.setCursor(10, 116);
  if (hits < 0) tft.println("nRF24: module not found");
  else tft.printf("nRF24: %d active channels", hits);
  tft.setCursor(10, 140); tft.println(lteLine.substring(0, 52));
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setCursor(10, 210);
  tft.println("Touch top half: refresh");
  tft.setCursor(10, 226);
  tft.println("Touch bottom half: power on PC");
}

void setup() {
  Serial.begin(115200);
  pinMode(21, OUTPUT);
  analogWrite(21, 160);
  tft.init();
  tft.setRotation(1);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  configTime(3600, 3600, "pool.ntp.org");
  radioOk = radio.begin();
  if (radioOk) { radio.setAutoAck(false); radio.setDataRate(RF24_1MBPS); }
  draw();
}

void loop() {
  // LTE scanner results arrive as text lines over USB serial.
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line.length()) lteLine = "LTE: " + line;
  }
  // Simple resistive-touch zones (raw read; calibrate per board if needed).
  uint16_t x, y;
  if (tft.getTouch(&x, &y)) {
    if (y > 160) powerOnPc();
    draw();
    delay(400);
  }
  if (millis() - lastRefresh > 30000) { lastRefresh = millis(); draw(); }
  delay(20);
}
