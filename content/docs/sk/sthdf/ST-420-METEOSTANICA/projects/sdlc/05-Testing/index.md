---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.414266+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "ea7d3780-4e48-42cd-8eb8-afc42b45601e"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "05 Testing"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Testovanie meteostanice."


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

# 05 Testing

## Prístup k testovaniu

Všetky funkcionality sme testovali **manuálne** priamo na prototype – zapojenom na
breadboarde a neskôr zostavenom v krabičke. Každý scenár sme prešli ručne (tlačidlá,
enkodér, Wi-Fi, predpoveď, nastavenia, šetrič) a výsledok sme overili pohľadom na displej
a výpisom zo Serial monitora v Arduino IDE.

**Automatizované testy (unit testy, CI) sme nerobili.** Firmvér je jeden Arduino sketch
úzko previazaný s hardvérom (displej, prerušenie enkodéra, tlačidlá, Wi-Fi), takže
automatizácia by si vyžadovala simuláciu hardvéru alebo testovací stend. Pri rozsahu
projektu bol ručný test na skutočnom zariadení rýchlejší a spoľahlivejší.

| | Manuálne testovanie | Automatizované testy |
|---|---|---|
| Rozsah | všetky funkcionality (TC-01 – TC-08) | – |
| Kde | reálny prototyp ESP32 + TFT + enkodér + tlačidlá | – |
| Ako | ručné kroky podľa test cases, kontrola displeja a Serial monitora | – |
| Kto | Marek Vatrt (hardvér a firmvér), Filip Zubaj (záznam výsledkov) | – |

- [✅ Test Cases](./test-cases.md)
- [🧪 QA Checklist](./qa-checklist.md)
- [📊 Test Results](./test-results.md)

**Navigation:** [⬆️ Up](../index.md) · [🏠 Home](../index.md)
