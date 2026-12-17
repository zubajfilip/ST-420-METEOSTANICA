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

Displej 2,8" ILI9341, 320×240 px na šírku. Navigácia: **K1** Senzory · **K2** Predpoveď ·
**K3** Nastavenia · **K4 / stlačenie enkodéra** Potvrdiť.

> ℹ️ **Inverzné farby:** náš displej zobrazuje farby invertovane (ako pri
> `tft.invertDisplay(true)`). Kód kreslí tmavé pozadie a farby `TFT_DARKGREEN`, `TFT_NAVY`,
> `TFT_DARKCYAN`, na displeji však vidno biele pozadie, ružovú, svetložltú a lososovú.
> Svetlé pozadie je cez deň dobre čitateľné, preto sme to tak nechali.
> Náhľady nižšie zodpovedajú tomu, čo je reálne vidno na displeji (pripravil Marek Vatrt).

| Obrazovka | Obsah |
|-----------|-------|
| **SENSORS** | hlavička „WEATHER STATION“, 2 karty OUTSIDE / INSIDE s teplotou a vlhkosťou |
| **WEATHER** | „&lt;MESTO&gt; FORECAST“, 3 riadky: čas, teplota, popis, vlhkosť, šanca dažďa, vietor |
| **SETTINGS** | 2 karty: Okresné mesto, Screensaver; výber enkodérom |
| **Podmenu** | zoznam možností (4 viditeľné), poradie „5/71“, označenie `[ACTIVE]` |
| **SAVER** | poskakujúci text „WEATHER“ |
| **ERROR** | chybová hláška (Wi-Fi / HTTP / JSON) |

## 1. Hlavná obrazovka – senzory (`PAGE_SENSORS`)

![Obrazovka senzorov – karty OUTSIDE a INSIDE](../../../img/obrazovky/tft-sensors.svg)

Dve karty s teplotou a vlhkosťou. Pri obnove hodnôt sa neprekresľuje celý displej, len
obdĺžniky s číslami (`updateSensorCardValues()`), takže obrazovka nebliká.

## 2. Predpoveď počasia (`PAGE_WEATHER`)

![Obrazovka predpovede – tri trojhodinové intervaly](../../../img/obrazovky/tft-weather.svg)

Tri najbližšie trojhodinové intervaly z OpenWeatherMap: čas, teplota, popis počasia
(anglicky, `lang=en`), vlhkosť, pravdepodobnosť dažďa a rýchlosť vetra. K2 predpoveď obnoví.

## 3. Nastavenia – hlavný zoznam (`SETTINGS_MAIN_LIST`)

![Nastavenia – hlavný zoznam](../../../img/obrazovky/tft-settings.svg)

Aktívna položka má modrý rámik. Otáčaním enkodéra sa vyberá položka, K4 otvorí jej hodnoty.
V päte je diagnostika enkodéra (`CLK` / `DT`).

## 4. Nastavenia – výber hodnoty (`SETTINGS_EDIT_VALUE`)

![Nastavenia – výber okresného mesta](../../../img/obrazovky/tft-settings-mesto.svg)

Zoznam 71 okresných miest (naraz 4 riadky), kurzor je modrý, aktuálne zvolená hodnota má
štítok `[ACTIVE]`. K4 alebo stlačenie enkodéra výber uloží.

## 5. Šetrič obrazovky (`PAGE_SAVER`)

![Šetrič obrazovky – pohyblivý nápis WEATHER](../../../img/obrazovky/tft-saver.svg)

Po nečinnosti (10 / 20 / 60 s, alebo vypnutý) sa nápis „WEATHER“ odráža od okrajov.
Ľubovoľné tlačidlo alebo enkodér ho zruší.

## 6. Chybová obrazovka (`PAGE_ERROR`)

![Chybová obrazovka – zlyhanie Wi-Fi](../../../img/obrazovky/tft-error.svg)

Zobrazí sa pri chybe Wi-Fi, HTTP alebo JSON. K1 vráti senzory, K2 skúsi predpoveď znova.

## Reálny prototyp
![Prototyp zhora – displej vo veku krabičky](../../../img/zariadenie-vrch.jpg)

Prechody medzi obrazovkami: [🔀 Softvérové diagramy](./software-diagrams.md).

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
