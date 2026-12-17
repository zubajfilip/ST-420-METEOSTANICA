# Firmware – ESP32 Smart Meteostanica

Arduino sketche pre ESP32, premigrované z [MarekVatrt/SMVIT](https://github.com/MarekVatrt/SMVIT) (commit `3db178b`).

| Sketch | Popis |
|--------|-------|
| `temp_kodik/temp_kodik.ino` | **aktuálna verzia** – TFT_eSPI (ILI9341 240×320), enkodér na prerušeniach, nastavenia (71 okresných miest), screensaver, OpenWeather API; DHT22 zatiaľ simulované |
| `gray_code_variant/gray_code_variant.ino` | variant aktuálnej verzie s Gray-code dekódovaním enkodéra (pôvodne v `todo.txt`) |
| `kodik/kodik.ino` | TFT ILI9341 (Adafruit), 2× DHT22, OpenWeather API |
| `ESP32_Weather_Station.ino` | prvá verzia – OLED SSD1306, 2× DHT22, Open-Meteo API |

## Prihlasovacie údaje
V sketchoch sú len placeholdery `YOUR_WIFI_SSID`, `YOUR_WIFI_PASSWORD`,
`YOUR_OPENWEATHER_API_KEY`. Pred nahraním do dosky ich nahraď vlastnými
hodnotami a **necommituj ich**.

Návod na nahratie: `content/docs/sk/sthdf/ST-420-METEOSTANICA/projects/sdlc/04-Implementation/setup-instructions.md`
