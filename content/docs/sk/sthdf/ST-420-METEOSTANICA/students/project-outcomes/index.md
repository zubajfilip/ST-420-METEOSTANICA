---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.298297+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "60586891-4b04-466c-a272-97106ac55f31"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Project Outcomes – ESP32 Smart Meteostanica"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Stav a výstupy projektu smart meteostanice."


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
tags: ["sthdf", "esp32", "iot", "outcomes"]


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


# 📦 Project Outcomes – ESP32 Smart Meteostanica

## 🔖 Stav projektu (k 2026-12-15)

| Časť | Stav | Poznámka |
|------|------|----------|
| TFT displej 240×320 (landscape UI) | ✅ funguje | stránky Sensors / Weather / Settings + screensaver |
| Otočný enkodér + 4 tlačidlá | ✅ funguje | ISR s debounce, 1 krok na detent |
| Predpoveď z OpenWeather API | ✅ funguje | 3 najbližšie 3-hodinové periódy, 12 okresných miest |
| Nastavenia (mesto, screensaver) | ✅ funguje | výber cez enkodér, potvrdenie BTN 4 |
| 2× DHT22 (dnu / vonku) | ⚠️ nefunguje | v `temp_kodik` sú hodnoty zatiaľ **simulované** |
| LED pásik WS2812B | 🚧 rozpracované | logika je v staršej verzii `ESP32_Weather_Station.ino` (OLED) |
| Zostavenie do krabičky | ✅ hotové | displej vo veku, tlačidlá a enkodér na boku, napájanie cez USB |

## 🧩 Vývoj firmvéru (verzie)
Všetky verzie sú v priečinku `firmware/` v koreni repozitára:

1. `firmware/ESP32_Weather_Station.ino` – prvá verzia: OLED SSD1306 128×64, 2× DHT22,
   LED pásik, Open-Meteo API (bez kľúča), °C/°F.
2. `firmware/kodik/kodik.ino` – prechod na 2.8" TFT ILI9341 (Adafruit knižnica), 2× DHT22, OpenWeather API.
3. `firmware/temp_kodik/temp_kodik.ino` – **aktuálna verzia**: TFT_eSPI, enkodér na prerušeniach,
   nastavenia a screensaver; DHT22 simulované.

## 🧩 Výstupy podľa SDLC / V-modelu
1. Business požiadavky – [Project Summary](../project-summary/index.md)
2. Top Level Architecture – [bloková schéma](../../projects/sdlc/03-Design/architecture-diagram.md)
3. Solution Architecture – [Code Structure](../../projects/sdlc/04-Implementation/code-structure.md)
4. Analysis – [Analysis](../../projects/sdlc/02-Analysis/index.md), [Feasibility Study](../../projects/sdlc/02-Analysis/feasibility-study.md)
5. Design – [Architecture Diagram](../../projects/sdlc/03-Design/architecture-diagram.md)
6. Implementation – [Used Technologies](../../projects/sdlc/04-Implementation/used-technologies.md), [Setup](../../projects/sdlc/04-Implementation/setup-instructions.md)
7. Verification & Testing – [Test Cases](../../projects/sdlc/05-Testing/test-cases.md), [Test Results](../../projects/sdlc/05-Testing/test-results.md)
8. Operation – [User Guide](../../projects/sdlc/08-Documentation/user-guide.md)

## 🏆 Finálny produkt
- Pôvodný repozitár s kódom: [github.com/MarekVatrt/SMVIT](https://github.com/MarekVatrt/SMVIT); kópia firmvéru je v `firmware/` tohto repozitára
- Vizualizácia cieľového vzhľadu:

![Možný vzhľad](../../img/possible_vyzor.jpg)

- **Reálny prototyp (december 2026):**

| Zhora | Z boku |
|---|---|
| ![Prototyp zhora](../../img/zariadenie-vrch.jpg) | ![Prototyp z boku](../../img/zariadenie-bok.jpg) |

- Popis hardvéru a zapojenia: [🔩 Hardvér](../../projects/sdlc/03-Design/hardware.md) ·
  [🔌 Schéma zapojenia](../../projects/sdlc/03-Design/wiring-diagram.md) ·
  [🔀 Softvérové diagramy](../../projects/sdlc/03-Design/software-diagrams.md)
- Video z prevádzky a fotky jednotlivých obrazoviek pribudnú.

## 🧭 Porovnanie s Project Summary
- **Hotové:** displej, ovládanie, API predpoveď, nastavenia.
- **Chýba:** reálne čítanie DHT22 (konflikt pinov s enkodérom na GPIO 25/26), LED pásik v TFT verzii.

---

## Navigácia
- [↩️ Späť](../index.md)
