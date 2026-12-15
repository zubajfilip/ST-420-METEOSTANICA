---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.411735+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "4179f135-4d37-4e29-a5f8-aaebd1603d04"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Setup Instructions"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Ako nahrať firmware do ESP32."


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
tags: ["sdlc", "esp32", "setup"]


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


# ⚙️ Setup Instructions

> Podrobný postup s montážou do krabičky a riešením problémov: [🛠️ Postup zostavenia a spustenia](./postup-zostavenia.md)

## Prerequisites
- [Arduino IDE 2.x](https://www.arduino.cc/en/software)
- Board package **esp32 by Espressif Systems** (Boards Manager)
- Knižnice z Library Manager: `TFT_eSPI`, `ArduinoJson`
  (pre staršie verzie aj `Adafruit GFX`, `Adafruit ILI9341`, `Adafruit SSD1306`,
  `DHT sensor library`, `Adafruit Unified Sensor`, `Adafruit NeoPixel`)
- Bezplatný API kľúč z [openweathermap.org](https://openweathermap.org/api)

## Postup
1. Otvor `firmware/temp_kodik/temp_kodik.ino` v Arduino IDE.
2. V `TFT_eSPI/User_Setup.h` nastav `ILI9341_2_DRIVER` a SPI piny displeja.
3. V sekcii `USER SETTINGS` nahraď `YOUR_WIFI_SSID`, `YOUR_WIFI_PASSWORD`
   a `YOUR_OPENWEATHER_API_KEY` vlastnými hodnotami.
   > ⚠️ Tieto hodnoty **nikdy necommituj** do repozitára.
4. Zapoj podľa hlavičky sketchu:
   - BTN 1 → GPIO 0, BTN 2 → GPIO 16, BTN 3 → GPIO 17, BTN 4 → GPIO 5 (všetky proti GND)
   - Enkodér: CLK → GPIO 25, DT → GPIO 26, SW → GPIO 33, + → 3.3V, GND → GND
5. Vyber dosku **ESP32 Dev Module**, port a nahraj (Upload).
6. Serial Monitor (115200 baud) vypíše `Ready. Initial CLK=1 DT=1` a pri otáčaní enkodéra `Encoder step: +1`

## Známe problémy
- GPIO 0 je boot pin – nedrž BTN 1 pri zapínaní/resete.
- GPIO 12 je boot-strapping pin – pull-up DHT22 môže zablokovať boot.
- DHT22 sú vo verzii `kodik` na GPIO 25/26, ktoré aktuálna verzia používa pre enkodér →
  treba ich presunúť na voľné piny.

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
