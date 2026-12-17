---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.412605+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "79eb8cb0-983c-413f-9a0a-ea689110cbbd"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Code Structure"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Štruktúra firmvéru meteostanice."


# 👥 AUTHORSHIP ------------------------------------------------------

# Hlavný autor – z globálneho configu
author: "Filip Zubaj"

# Zoznam autorov – generuje skript
authors:
  - "Filip Zubaj"
  - "Marek Vatrt"


# 🗂 CLASSIFICATION ---------------------------------------------------

# Nadradená kategória – môže doplniť používateľ
category: ""

# Typ dokumentu (guide, case, tutorial...) – používateľ (voliteľné)
type: ""

# Priorita (low/medium/high) – voliteľné
priority: ""

# Tagy – odporúča sa 2–6 tagov.
# Typy tagov:
#   - rámce: knife, 7ds, sdlc, q12
#   - účel: tutorial, guide, pattern, case-study
#   - téma: git, backup, ai, communication
#   - úroveň: beginner, intermediate, advanced
tags: ["sdlc", "esp32", "firmware"]


# 🌍 LOCALIZATION -----------------------------------------------------

# Jazyk dokumentu – doplní skript podľa štruktúry
locale: "sk"


# 🕒 LIFECYCLE --------------------------------------------------------

# Dátum vytvorenia – generuje skript
created: "2026-11-16 15:48"

# Dátum poslednej úpravy – dopĺňa človek
modified: "2026-11-16 15:48"

# Stav dokumentu – default "backlog"
status: "draft"

# Viditeľnosť – default "public"
privacy: "public"


# ⚖ INTELLECTUAL PROPERTY -------------------------------------------

# Držiteľ práv k obsahu – dopĺňa skript
rights_holder_content: "Filip Zubaj, Marek Vatrt"

# Systémový vlastník práv
rights_holder_system: "CAA / KNIFE / LetItGrow"

# Licencia
license: "CC-BY-NC-SA-4.0"

# Disclaimer
disclaimer: "Use at your own risk. Methods provided as-is; participation is voluntary and context-aware."

# Copyright
copyright: "© 2026 Filip Zubaj, Marek Vatrt"


# 🔗 ORIGIN / PROVENANCE ---------------------------------------------

# Repozitár pôvodu
origin_repo: "MarekVatrt/SMVIT"

# URL pôvodného repozitára
origin_repo_url: "https://github.com/MarekVatrt/SMVIT"

# Commit pôvodu
origin_commit: "3db178b"

# Branch pôvodu
origin_branch: ""

# Systém pôvodu (CAA/KNIFE/STHDF…)
origin_system: "CAA"

# Pôvodný autor
origin_author: "Filip Zubaj, Marek Vatrt"

# Importovaný zdroj
origin_imported_from: "github.com/MarekVatrt/SMVIT@3db178b"

# Dátum importu
origin_import_date: "2026-11-16"


# 🧱 RESERVED ---------------------------------------------------------

fm_reserved1: ""
fm_reserved2: ""
---

<!-- SDLC_INSTANCE_ID: ST-420-METEOSTANICA -->


# 🧩 Code Structure

Firmware je v priečinku `firmware/` v koreni repozitára (Arduino sketche – každý
sketch je vo svojom priečinku s rovnakým názvom, ako vyžaduje Arduino IDE).

```text
firmware/
├── ESP32_Weather_Station.ino          # v1: OLED SSD1306, 2× DHT22, Open-Meteo
├── kodik/kodik.ino                    # v2: TFT ILI9341 (Adafruit), 2× DHT22, OpenWeather
├── gray_code_variant/                 # variant v3 s Gray-code dekódovaním enkodéra
│   └── gray_code_variant.ino
└── temp_kodik/temp_kodik.ino          # v3 (AKTUÁLNA): TFT_eSPI, enkodér na ISR, nastavenia
```

## Moduly v aktuálnej verzii (`temp_kodik.ino`)
| Sekcia | Úloha |
|--------|-------|
| USER SETTINGS | Wi-Fi SSID/heslo, OpenWeather API kľúč (placeholdery) |
| PIN CONFIGURATION | tlačidlá GPIO 0/16/17/5, enkodér CLK 25, DT 26, SW 33 |
| ROTARY ENCODER ISR | prerušenie s debounce, 1 krok na detent |
| PAGES & SETTINGS STATE | stránky `SENSORS / WEATHER / SETTINGS / SAVER / ERROR`, 71 okresných miest |
| DISPLAY HELPERS | hlavička, päta, karty senzorov |
| SETTINGS PAGE | zoznam nastavení + podmenu (mesto, screensaver) |
| SCREEN SAVER | animovaný text po nečinnosti (10 s / 20 s / 60 s / Off) |
| INPUT HANDLING | debounce tlačidiel (35 ms) |
| OPENWEATHER | pripojenie k Wi-Fi, HTTPS GET, filtrovaný JSON (3 periódy) |
| SETUP / LOOP | inicializácia, spracovanie vstupov, periodický refresh |

## Diagram komponentov firmvéru
Logické moduly v `temp_kodik.ino`, rozhrania medzi nimi a použité knižnice.

![Komponenty firmvéru](../../../img/diagramy/komponenty-firmveru.png)

<details>
<summary>Zdrojový kód diagramu (Mermaid) – Komponenty firmvéru</summary>

```mermaid
flowchart TB
    MAIN["MainLoop<br/>setup(), loop()"]
    subgraph IN["Vstupy"]
        BTN["InputHandling<br/>buttonPressed(), debounce 35 ms"]
        ISR["EncoderISR<br/>encoderISR(), readRotaryEncoder()"]
    end
    subgraph UI["Obrazovky"]
        PM["PageManager<br/>drawSensorPage(), showWeather()"]
        SET["SettingsUI<br/>handleSettingsRotation(), handleSettingsConfirm()"]
        SAV["ScreenSaver<br/>enterScreenSaver(), animateScreenSaver()"]
        DH["DisplayHelpers<br/>drawHeader(), drawFooter(), drawSensorCard()"]
    end
    SS["SensorSource «data»<br/>updateSimulatedSensors() → DHT22"]
    WC["WeatherClient «data»<br/>connectWiFi(), fetchForecast()"]
    subgraph LIB["Knižnice «library»"]
        TFTL["TFT_eSPI"]
        JSON["ArduinoJson"]
        NET["WiFi, WiFiClientSecure, HTTPClient"]
    end

    MAIN -- "IButtons" --> BTN
    MAIN -- "IEncoderSteps" --> ISR
    MAIN --> PM
    MAIN --> SET
    MAIN --> SAV
    PM -- "ISensorValues" ---> SS
    PM -- "IForecast" --> WC
    SET -. "zvolené mesto" .-> WC
    PM --> DH
    SET --> DH
    SAV --> DH
    DH -. "«use»" .-> TFTL
    WC -. "«use»" .-> JSON
    WC -. "«use»" .-> NET

    classDef sw fill:#dcfce7,stroke:#16a34a;
    classDef lib fill:#eeeeee,stroke:#888;
    class MAIN,BTN,ISR,PM,SET,SAV,DH,WC,SS sw
    class TFTL,JSON,NET lib
```

</details>

## Parametre na úpravu správania

Čo sa dá zmeniť priamo v `temp_kodik.ino` bez zásahu do logiky (čísla riadkov platia pre
verziu z commitu `dc96c17`):

| Čo chceme zmeniť | Kde v kóde | Ako |
|------------------|------------|-----|
| Citlivosť enkodéra | r. 65, `encoderISR()`: `if (now - lastEncIsrUs < 2500) return;` | menej (800–1200 µs) = zachytí aj rýchle otáčanie; viac (4000–5000 µs), ak jeden klik preskočí 2 položky |
| Smer otáčania enkodéra | r. 77: `encStepQueue += (dt == HIGH) ? 1 : -1;` | vymeniť na `-1 : 1` alebo prehodiť vodiče CLK a DT |
| Odozva tlačidiel | r. 44: `DEBOUNCE_MS = 35` | 15–20 ms rýchlejšia reakcia, 50–80 ms ak vznikajú dvojkliky |
| Obnova hodnôt senzorov | r. 46: `SIMULATED_SENSOR_INTERVAL_MS = 10000` | v ms; DHT22 zvládne meranie najviac raz za 2 s |
| Otočenie displeja | r. 697: `tft.setRotation(1);` | `3` = otočené o 180°, `0` / `2` = na výšku |
| Predvolené mesto a šetrič | r. 167 `selectedCityIndex = 0`, r. 172 `selectedSaverIndex = 1` | index do `okresneMesta[]` (0 = Bánovce nad Bebravou, 4 = Bratislava); šetrič 0 = 10 s, 1 = 20 s, 2 = 60 s, 3 = Off |
| Rýchlosť šetriča | r. 463 `lastSaverFrameMs < 35`, r. 180–181 `saverDX`, `saverDY` | menší interval alebo väčší krok = rýchlejší pohyb |
| Jazyk popisu počasia | r. 563: `lang=en` | `lang=sk` vráti popisy po slovensky (diakritiku však font displeja nezobrazí) |

## Plán: prechod na reálne DHT22

Teraz hodnoty generuje `updateSimulatedSensors()`. Po zapojení senzorov na **GPIO 21
(vonku)** a **GPIO 22 (dnu)** – napájanie 3,3 V a GND z breadboardu – stačia tieto úpravy:

1. Knižnica a piny na začiatku súboru:

```cpp
#include <DHT.h>   // Adafruit DHT sensor library

#define DHT_OUTSIDE_PIN 21
#define DHT_INSIDE_PIN  22
#define DHT_TYPE        DHT22

DHT dhtOutside(DHT_OUTSIDE_PIN, DHT_TYPE);
DHT dhtInside(DHT_INSIDE_PIN, DHT_TYPE);
```

2. V `setup()` nahradiť `randomSeed(...)` volaniami `dhtOutside.begin();` a `dhtInside.begin();`.

3. V `updateSimulatedSensors()` čítať senzory a chybné merania (`NaN`) ignorovať:

```cpp
void updateSimulatedSensors() {
  float outT = dhtOutside.readTemperature();
  float outH = dhtOutside.readHumidity();
  float inT  = dhtInside.readTemperature();
  float inH  = dhtInside.readHumidity();

  if (!isnan(outT)) outsideTemp = outT;
  if (!isnan(outH)) outsideHumidity = outH;
  if (!isnan(inT))  insideTemp = inT;
  if (!isnan(inH))  insideHumidity = inH;

  lastSensorUpdateMs = millis();
}
```

4. Voliteľne: pri odpojenom senzore zobraziť na karte `--.-` namiesto starej hodnoty.

## Konvencie
- Prihlasovacie údaje sa **necommitujú** – v repozitári sú len placeholdery `YOUR_…`.
- Pomenovanie pinov cez `#define …_PIN`, stavové premenné globálne (Arduino štýl).

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
