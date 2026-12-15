---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.414588+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "446b5cef-c0b9-400f-8e89-5f0193d62659"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Test Results"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Výsledky testovania."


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

# 📊 Test Results

Stav k 2026-11-16 (podľa vývoja firmvéru; formálne testovanie ešte prebehne).

| ID | Výsledok | Poznámka |
|----|----------|----------|
| TC-01 | ✅ | |
| TC-02 | ✅ | hodnoty sú zatiaľ simulované |
| TC-03 | ❌ | DHT22 nefungujú (konflikt GPIO 25/26 s enkodérom) |
| TC-04 | ✅ | |
| TC-05 | ⏳ | netestované |
| TC-06 | ✅ | |
| TC-07 | ✅ | po prechode na ISR s debounce |
| TC-08 | ✅ | |
| TC-09 | ⏳ | LED pásik nie je v TFT verzii zapojený |

> Testy prebiehali priebežne počas vývoja (november 2026) na prototype na breadboarde – hardvér
> testoval Marek Vatrt, dokumentáciu výsledkov spracoval Filip Zubaj. Formálne
> pretestovanie celej sady je naplánované po oprave DHT22 (CR-01).

> **Aktualizácia 2026-12-15:** prototyp je zostavený v krabičke (displej vo veku, tlačidlá
> a enkodér na boku). Výsledky vyššie platia aj pre zostavené zariadenie; DHT22 stále
> zobrazujú simulované hodnoty. Fotky: [🔩 Hardvér](../03-Design/hardware.md).

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
