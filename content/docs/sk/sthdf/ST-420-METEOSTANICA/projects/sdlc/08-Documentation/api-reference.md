---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.410632+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "33150fcd-2ee3-4ae5-a488-c95d6717563b"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "API Reference"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Externé API použité vo firmvéri."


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
tags: ["sdlc", "documentation", "api"]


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

# 🔌 API Reference

## OpenWeather – 5 day / 3 hour forecast (aktuálna verzia)
```text
GET https://api.openweathermap.org/data/2.5/forecast
    ?q=<Mesto>,SK&units=metric&cnt=3&lang=en&appid=<API_KEY>
```
Použité polia odpovede (filtrované cez ArduinoJson):

| Pole | Význam |
|------|--------|
| `city.timezone` | posun časového pásma (s) |
| `list[i].dt` | čas periódy (Unix) |
| `list[i].main.temp` / `.humidity` | teplota (°C), vlhkosť (%) |
| `list[i].weather[0].description` | popis počasia |
| `list[i].wind.speed` | vietor (m/s) |
| `list[i].pop` | pravdepodobnosť zrážok (0–1) |

Dokumentácia: [openweathermap.org/forecast5](https://openweathermap.org/forecast5)

## Open-Meteo (verzia v1, bez kľúča)
- Geokódovanie: `https://geocoding-api.open-meteo.com/v1/search?name=<Mesto>`
- Predpoveď: `https://api.open-meteo.com/v1/forecast?latitude=…&longitude=…`

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
