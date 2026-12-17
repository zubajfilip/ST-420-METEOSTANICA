---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.414901+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "3f08d364-2258-4fec-be3d-64d53d2586d5"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Test Cases"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Testovacie scenáre."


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
tags: ["sdlc", "testing"]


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

# ✅ Test Cases

Všetky scenáre sa vykonávajú **manuálne** na zariadení (K1–K4 = tlačidlá, SW = stlačenie enkodéra).

| ID | Názov | Kroky | Očakávaný výsledok |
|----|-------|-------|--------------------|
| TC-01 | Štart | zapnúť ESP32 | Serial: `Ready. Initial CLK=… DT=…`, zobrazí sa stránka SENSORS |
| TC-02 | Stránka senzorov | stlačiť K1 | 2 karty OUTSIDE / INSIDE s teplotou a vlhkosťou |
| TC-03 | Reálne DHT22 | zohriať senzor v ruke | teplota na karte stúpne |
| TC-04 | Predpoveď | stlačiť K2 (Wi-Fi dostupná) | 3 periódy predpovede pre zvolené mesto |
| TC-05 | Chyba Wi-Fi | zlé SSID, stlačiť K2 | po ~15 s „WEATHER ERROR – WiFi connection failed“ |
| TC-06 | Zmena mesta | K3 → enkodér na „Okresné mesto“ → K4 → vybrať Kosice → K4 → K2 | predpoveď pre Košice |
| TC-07 | Enkodér | otočiť o 1 klik v podmenu | kurzor sa posunie presne o 1 položku |
| TC-08 | Screensaver | nastaviť 10 s, nechať bez dotyku | po 10 s screensaver, ľubovoľné tlačidlo ho zruší |

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
