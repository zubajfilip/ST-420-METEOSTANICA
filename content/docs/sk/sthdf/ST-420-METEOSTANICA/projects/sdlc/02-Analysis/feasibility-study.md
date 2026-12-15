---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.418446+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "f4894102-a30b-462c-8220-48ffc82ff258"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Feasibility Study"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Uskutočniteľnosť projektu."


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
tags: ["sdlc", "analysis"]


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

# 📈 Feasibility Study

## Technická
- ESP32 má Wi-Fi aj dostatok GPIO pre displej, 2 senzory, 4 tlačidlá, enkodér a LED pásik. ✅
- Displej, enkodér a API už fungujú v aktuálnom firmvéri. ✅
- **Problém:** obmedzený počet „bezpečných“ GPIO – boot-strapping piny (GPIO0, 2, 12, 15)
  a konflikt DHT22 s enkodérom na GPIO 25/26. Riešiteľné premapovaním pinov. ⚠️

## Ekonomická
- Komponenty sú lacné (jednotky eur za kus), plánované upgrady: LDR ~0.50 €, PIR ~1.50 €, BMP280 ~2.00 €.
- OpenWeather API je pre tento rozsah zdarma.
| Komponent | Odhad ceny |
|-----------|-----------:|
| ESP32 DevKit (ESP-WROOM-32) | ~6 € |
| 2× DHT22 | ~6 € |
| 2.8" SPI TFT ILI9341 | ~8 € |
| LED pásik WS2812B (1 m) | ~5 € |
| Rotary encoder KY-040 | ~1 € |
| 4× tlačidlo | ~1 € |
| Breadboard, káble, rezistory | ~4 € |
| **Spolu** | **~31 €** |

_Orientačný odhad podľa bežných cien v e-shopoch; krabička (3D tlač) a napájací zdroj nie sú zahrnuté._

## Organizačná
- Tím 2 ľudí: Marek Vatrt (hardvér, firmware), Filip Zubaj (návrh, diagramy, dokumentácia); spoločný GitHub repozitár.
- Kapacita 3–5 hodín týždenne na člena.
- Termín: prototyp do januára.

**Záver:** projekt je uskutočniteľný, hlavné riziko je hardvérové zapojenie.

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
