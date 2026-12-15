---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.415303+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "a3c44cf0-40fa-46a1-80a7-84e7132d20f3"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "UI Mockups"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Obrazovky displeja meteostanice."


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
tags: ["sdlc", "design", "ui"]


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

# 🎨 UI Mockups

Displej 320×240 na šírku. Navigácia: **BTN 1** Senzory · **BTN 2** Predpoveď · **BTN 3** Nastavenia · **BTN 4 / stlačenie enkodéra** Potvrdiť.

| Obrazovka | Obsah |
|-----------|-------|
| **SENSORS** | hlavička „WEATHER STATION“, 2 karty OUTSIDE (zelená) / INSIDE (modrá) s teplotou a vlhkosťou |
| **WEATHER** | „&lt;MESTO&gt; FORECAST“, 3 riadky: čas, teplota, popis, vlhkosť, šanca dažďa, vietor |
| **SETTINGS** | 2 karty: Okresné mesto, Screensaver; výber enkodérom |
| **Podmenu** | zoznam možností (4 viditeľné), označenie `[ACTIVE]` |
| **SAVER** | poskakujúci text „WEATHER“ |
| **ERROR** | chybová hláška (Wi-Fi / HTTP / JSON) |

## Cieľový vzhľad zariadenia
![Možný vzhľad meteostanice](../../../img/possible_vyzor.jpg)

> Obrázok vyššie je vizualizácia cieľového vzhľadu.

## Reálny prototyp
![Prototyp zhora – displej vo veku krabičky](../../../img/zariadenie-vrch.jpg)

> ✏️ Fotky jednotlivých obrazoviek (SENSORS, WEATHER, SETTINGS, SAVER) na zapnutom zariadení ešte chýbajú.

Prechody medzi obrazovkami: [🔀 Softvérové diagramy](./software-diagrams.md).

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
