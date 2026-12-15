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
├── ESP32_Weather_Station.ino          # v1: OLED SSD1306, 2× DHT22, LED pásik, Open-Meteo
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
| PAGES & SETTINGS STATE | stránky `SENSORS / WEATHER / SETTINGS / SAVER / ERROR`, 12 okresných miest |
| DISPLAY HELPERS | hlavička, päta, karty senzorov |
| SETTINGS PAGE | zoznam nastavení + podmenu (mesto, screensaver) |
| SCREEN SAVER | animovaný text po nečinnosti (10 s / 20 s / 60 s / Off) |
| INPUT HANDLING | debounce tlačidiel (35 ms) |
| OPENWEATHER | pripojenie k Wi-Fi, HTTPS GET, filtrovaný JSON (3 periódy) |
| SETUP / LOOP | inicializácia, spracovanie vstupov, periodický refresh |

## Konvencie
- Prihlasovacie údaje sa **necommitujú** – v repozitári sú len placeholdery `YOUR_…`.
- Pomenovanie pinov cez `#define …_PIN`, stavové premenné globálne (Arduino štýl).

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
