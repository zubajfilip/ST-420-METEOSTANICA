---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.295574+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "025f1e6b-576f-484e-a2b0-50c9d7286472"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Pitch – ESP32 Smart Meteostanica"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Podklady k pitchu projektu."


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
tags: ["sthdf", "esp32", "pitch"]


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


# 🎤 Pitch Presentation – ESP32 Smart Meteostanica

## 1. Problém
- Predpoveď v mobile nepovie, aká teplota je **práve teraz pri našom okne** – ani
  rýchlo a vizuálne, keď ráno vstaneme.

## 2. Riešenie
- Lacná smart meteostanica na ESP32: 2× DHT22 (dnu/vonku), online predpoveď cez API,
  farebný TFT displej a LED pásik, ktorý farbou povie, či vonku mrzne alebo je na kraťasy.

## 3. Hodnota
- Študenti a začiatočníci s IoT – praktická ukážka senzorov, API a UI na mikrokontroléri.
- Makeri – otvorený, rozšíriteľný základ (Home Assistant, ďalšie senzory).
- Každý – jeden pohľad a vie, ako sa obliecť.

## 4. Biznis model
- Open-source projekt; hypoteticky DIY kit (ESP32 + senzory + 3D tlačená krabička)
  za cenu pod 20 €, prípadne workshopy pre stredné školy.

## 5. Tím
- **Filip Zubaj** – návrh systému, diagramy a dokumentácia; učí sa fyzickú informatiku
- **Marek Vatrt** – hardvér a firmware; skúsenosti s mikrokontrolérmi z bakalárskej práce

## 6. Call to action
- Feedback na UI a vizualizáciu, tipy na spoľahlivé zapojenie senzorov.

## 🛠️ Štruktúra pitchu
1. **Problém** – mobil nestačí, chceme lokálne dáta a rýchly vizuál.
2. **Riešenie** – ESP32 meteostanica (fotka/vizualizácia nižšie).
3. **Trh / Kontext** – IoT začiatočníci, makeri, domácnosti.
4. **Tím** – kto čo robí.
5. **Výzva** – čo potrebujeme dokončiť (DHT22, LED pásik, krabička).

![Možný vzhľad](../../img/possible_vyzor.jpg)

Reálny prototyp (december 2026):

![Prototyp meteostanice](../../img/zariadenie-vrch.jpg)

## ⏱️ Časovanie
- Max 5–7 minút na prezentáciu
- 2–3 minúty Q&A

## 📊 Podklady
- 3–5 slajdov (stručné, vizuálne)
- 1 demo / ukážka výsledku

## Navigácia
- [↩️ Späť](../index.md)
