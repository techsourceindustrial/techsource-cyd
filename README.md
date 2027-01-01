# TechSource CYD

Original home dashboard firmware for the CYD board (ESP32 + ILI9341
320x240 display, external antenna), written from scratch by TechSource.
It is **not a fork of Bruce** and contains no Bruce code or assets; it is
an independent project inspired by the idea of a home dashboard on CYD.

Features:

- Status screen: PC online/offline via an HTTP metrics endpoint, helper
  ESP32 board status
- Remote PC power-on through ntfy (topic and secret from your config)
- Clock (NTP) and weather from the public Open-Meteo API, location from config
- nRF24L01 channel activity scan when the module is wired up (CE=GPIO4, CSN=GPIO5)
- LTE cell scanner results shown from text lines arriving over USB serial
- Wi-Fi and all secrets from a local `config.h` (see `src/config.example.h`)

Build with PlatformIO: copy `src/config.example.h` to `src/config.h`, fill
in your values, then `pio run -e cyd -t upload`. Libraries: Arduino-ESP32,
TFT_eSPI (Bodmer) and RF24 (TMRh20), fetched by PlatformIO under their own
licenses.

## License

MIT — see `LICENSE`. Copyright (c) 2027 TechSource.

---

# TechSource CYD (dodatek PL)

Oryginalne firmware panelu domowego na płytkę CYD (ESP32 + ekran ILI9341),
napisane od zera przez TechSource. To **nie jest fork Bruce** i nie zawiera
kodu ani grafik Bruce; projekt jest inspirowany pomysłem dashboardu na CYD.
Funkcje: status PC i płytki pomocniczej po HTTP, włączanie PC przez ntfy,
zegar NTP i pogoda z Open-Meteo, skaner kanałów nRF24 oraz wyniki skanera
LTE z portu szeregowego USB. Sekrety trzymaj w lokalnym `config.h`.
