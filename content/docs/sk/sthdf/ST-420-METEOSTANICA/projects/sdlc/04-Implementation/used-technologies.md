---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.411329+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "f0dd6822-346e-49dc-9468-18da25c8165d"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Used Technologies"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Hardvér, knižnice a API použité v projekte."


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
tags: ["sdlc", "esp32", "hardware"]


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


# 🧰 Used Technologies

## Hardvér
| Komponent | Použitie |
|-----------|----------|
| ESP32 DevKit (ESP-WROOM-32, 38-pin) | mikrokontrolér + Wi-Fi |
| 2× DHT22 | teplota a vlhkosť dnu / vonku |
| 2.8" 240×320 SPI TFT (ILI9341) | hlavný displej (v1 používala OLED SSD1306 128×64) |
| LED pásik WS2812B | farebná vizualizácia teploty |
| Rotary encoder KY-040 | navigácia v menu |
| 4× tlačidlo | prepínanie stránok, API, nastavenia, potvrdenie |

## Softvér a knižnice
| Knižnica | Prečo |
|----------|-------|
| Arduino core for ESP32 (`WiFi`, `WiFiClientSecure`, `HTTPClient`) | Wi-Fi a HTTPS requesty |
| [ArduinoJson](https://arduinojson.org/) v6/v7 | parsovanie odpovede API s filtrom (šetrí RAM) |
| [TFT_eSPI](https://github.com/Bodmer/TFT_eSPI) | rýchly driver pre TFT (aktuálna verzia) |
| Adafruit GFX + Adafruit ILI9341 | driver TFT vo verzii `kodik` |
| Adafruit SSD1306 | OLED vo verzii v1 |
| DHT sensor library + Adafruit Unified Sensor | čítanie DHT22 |
| Adafruit NeoPixel | LED pásik WS2812B |

## API
- [OpenWeather 5-day / 3-hour forecast](https://openweathermap.org/forecast5) – vyžaduje bezplatný API kľúč.
- [Open-Meteo](https://open-meteo.com/) – bez kľúča (verzia v1).

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
