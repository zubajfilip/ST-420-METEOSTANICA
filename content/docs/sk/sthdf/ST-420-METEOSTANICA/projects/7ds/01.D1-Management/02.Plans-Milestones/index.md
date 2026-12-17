---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.448558+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "674fa1d2-66d5-40db-8f4a-cf7db4e295a9"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Plans & Milestones"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Plán a míľniky projektu."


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
tags: ["7ds", "management"]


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

# Plans & Milestones

| Míľnik | Termín | Stav |
|--------|--------|------|
| Návrh projektu, bloková schéma, README | 2026-11-02 | ✅ |
| Prvý firmware (OLED, DHT22, API) | 2026-11-02 | ✅ |
| TFT displej + OpenWeather | 2026-11-15 | ✅ |
| Enkodér, nastavenia, screensaver | 2026-11-16 | ✅ |
| Funkčné DHT22 (CR-01) | 2026-11-30 | ⏳ |
| Krabička / finálne zostavenie | 2026-12-15 | ✅ |
| Pitch | 2026-12-14 | ⏳ |
| Finálna prezentácia | január 2027 | ⏳ |

## Harmonogram (Gantt)

![Harmonogram projektu](../../../../img/diagramy/harmonogram.png)

Sivé = hotové, červené = po termíne (CR-01 DHT22), červená zvislá čiara = dnešok.

<details>
<summary>Zdrojový kód diagramu (Mermaid) – Harmonogram</summary>

```mermaid
gantt
    title Harmonogram projektu ESP32 Smart Meteostanica
    dateFormat YYYY-MM-DD
    axisFormat %d.%m.
    todayMarker stroke-width:3px,stroke:#ef4444
    section Návrh a dokumentácia
    Návrh projektu, README, bloková schéma      :done, n1, 2026-11-02, 1d
    SDLC, 7Ds, KNIFE, diagramy                   :done, n2, 2026-11-16, 2026-12-17
    section Firmware
    v1 – OLED, DHT22, Open-Meteo                 :done, f1, 2026-11-02, 1d
    v2 – TFT ILI9341, OpenWeather                :done, f2, 2026-11-03, 2026-11-15
    v3 – TFT_eSPI, enkodér, nastavenia           :done, f3, 2026-11-15, 2026-11-16
    Funkčné DHT22 (CR-01)                        :crit, f4, 2026-11-17, 2026-11-30
    section Hardvér
    Zostavenie do krabičky                       :done, h1, 2026-11-17, 2026-12-15
    section Prezentácia
    Pitch                                        :milestone, p1, 2026-12-14, 0d
    Finálna prezentácia (január 2027)            :p2, 2027-01-04, 2027-01-29
```

</details>

**Navigation:** [⬆️ Up](../index.md) · [🏠 Home](../../index.md)
