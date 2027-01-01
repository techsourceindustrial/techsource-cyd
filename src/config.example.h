#pragma once
// Copy to config.h and fill in your own values. Never commit config.h.
#define WIFI_SSID "your-ssid"
#define WIFI_PASSWORD "your-password"
// PC metrics endpoint, e.g. a small HTTP server returning JSON/plain text.
#define PC_METRICS_URL "http://192.168.1.10:8765/metrics"
// ESP32 helper board status page.
#define HELPER_URL "http://192.168.1.50/"
// ntfy topic + command secret for remote PC power-on.
#define NTFY_TOPIC "change-me-random-topic"
#define CMD_SECRET "change-me-random-secret"
// Weather location (example: Warsaw).
#define WX_LAT "52.23"
#define WX_LON "21.01"
