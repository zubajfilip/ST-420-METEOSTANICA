---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.416115+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "97d3a5d4-286c-4a4c-ae21-63346e12157c"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Data Model"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Dátové štruktúry vo firmvéri."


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
tags: ["sdlc", "design"]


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

# 🗃️ Data Model

Meteostanica nemá databázu – dáta žijú v RAM ESP32 (`temp_kodik.ino`).

![Dátový model firmvéru](../../../img/diagramy/datovy-model.png)

Triedy so stereotypom `«struct»` sú skutočné štruktúry v kóde (`ForecastPeriod`, `ButtonState`).
Triedy `«global»` sú logické skupiny globálnych premenných, ktoré spolu súvisia
(napr. `WeatherCache` = `forecast[3]`, `forecastCount`, `lastError`).

<details>
<summary>Zdrojový kód diagramu (Mermaid) – Dátový model</summary>

```mermaid
classDiagram
    direction LR
    class ForecastPeriod {
        <<struct>>
        char timeLabel[18]
        char description[32]
        float temperature
        int humidity
        int rainPercent
        float windSpeed
    }
    class WeatherCache {
        <<global>>
        ForecastPeriod forecast[3]
        int forecastCount
        String lastError
    }
    class SensorReadings {
        <<global>>
        float outsideTemp
        float outsideHumidity
        float insideTemp
        float insideHumidity
        uint32_t lastSensorUpdateMs
    }
    class Settings {
        <<global>>
        int selectedCityIndex = 0
        int selectedSaverIndex = 1
    }
    class UiState {
        <<global>>
        Page currentPage
        SettingsMode settingsMode
        int settingsCursor
        int subMenuCursor
        uint32_t lastActivityMs
    }
    class ButtonState {
        <<struct>>
        bool lastRaw
        bool stable
        uint32_t changedAt
    }
    class EncoderState {
        <<global>>
        volatile int encStepQueue
        volatile uint32_t lastEncIsrUs
        volatile uint8_t lastStableClk
    }
    class Page {
        <<enumeration>>
        PAGE_SENSORS
        PAGE_WEATHER
        PAGE_SETTINGS
        PAGE_SAVER
        PAGE_ERROR
    }
    class SettingsMode {
        <<enumeration>>
        SETTINGS_MAIN_LIST
        SETTINGS_EDIT_VALUE
    }
    class OkresneMesto {
        <<enumeration>>
        Banovce nad Bebravou
        Banska Bystrica
        …
        Zvolen
    }
    class SaverOption {
        <<enumeration>>
        10 s
        20 s
        60 s
        Off
    }
    WeatherCache "1" *-- "0..3" ForecastPeriod
    UiState --> Page
    UiState --> SettingsMode
    Settings --> OkresneMesto : selectedCityIndex (71 miest)
    Settings --> SaverOption : selectedSaverIndex
    Settings ..> WeatherCache : mesto určuje dotaz na API
    UiState "1" *-- "5" ButtonState : K1–K4 + SW
```

</details>

| Štruktúra | Popis |
|-----------|-------|
| `ForecastPeriod forecast[3]` | 3 najbližšie 3-hodinové periódy z OpenWeather |
| `okresneMesta[71]` | všetkých 71 okresných miest SR abecedne – od Bánoviec nad Bebravou po Zvolen (bez diakritiky, font displeja ju nemá) |
| `saverLabels / saverValuesMs` | 10 s / 20 s / 60 s / Off |
| `Page` | `SENSORS`, `WEATHER`, `SETTINGS`, `SAVER`, `ERROR` |

> Nastavenia sa zatiaľ po reštarte nezachovávajú (verzia v1 používala `Preferences` – flash).

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
