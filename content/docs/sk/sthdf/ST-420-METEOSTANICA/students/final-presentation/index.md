---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.290086+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "d3d41e3a-1737-4dd5-b46b-828d95631a5c"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "final presentation"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Final Presentation – ESP32 Smart Meteostanica (PRJ 420)"


# 👥 AUTHORSHIP ------------------------------------------------------

# Hlavný autor – z globálneho configu
author: "Roman Kazicka"

# Zoznam autorov – generuje skript
authors:
  - "Roman Kazicka"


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
tags: []


# 🌍 LOCALIZATION -----------------------------------------------------

# Jazyk dokumentu – doplní skript podľa štruktúry
locale: "sk"


# 🕒 LIFECYCLE --------------------------------------------------------

# Dátum vytvorenia – generuje skript
created: "2026-11-16 15:48"

# Dátum poslednej úpravy – dopĺňa človek
modified: "2026-11-16 15:48"

# Stav dokumentu – default "backlog"
status: "backlog"

# Viditeľnosť – default "public"
privacy: "public"


# ⚖ INTELLECTUAL PROPERTY -------------------------------------------

# Držiteľ práv k obsahu – dopĺňa skript
rights_holder_content: "Roman Kazicka"

# Systémový vlastník práv
rights_holder_system: "CAA / KNIFE / LetItGrow"

# Licencia
license: "CC-BY-NC-SA-4.0"

# Disclaimer
disclaimer: "Use at your own risk. Methods provided as-is; participation is voluntary and context-aware."

# Copyright
copyright: "© 2025 Roman Kazicka"


# 🔗 ORIGIN / PROVENANCE ---------------------------------------------

# Repozitár pôvodu
origin_repo: ""

# URL pôvodného repozitára
origin_repo_url: ""

# Commit pôvodu
origin_commit: ""

# Branch pôvodu
origin_branch: ""

# Systém pôvodu (CAA/KNIFE/STHDF…)
origin_system: "CAA"

# Pôvodný autor
origin_author: "Roman Kazicka"

# Importovaný zdroj
origin_imported_from: ""

# Dátum importu
origin_import_date: ""


# 🧱 RESERVED ---------------------------------------------------------

fm_reserved1: ""
fm_reserved2: ""
---

<!-- SDLC_INSTANCE_ID: ST-420-METEOSTANICA -->

# 🎬 Final Presentation – ESP32 Smart Meteostanica

> Osnova finálnej prezentácie. Stav k 2026-12-17.

## 🔖 Stav projektu

| Funguje ✅ | Nefunguje / chýba ⚠️ |
|-----------|----------------------|
| TFT displej 320×240, stránky Senzory / Predpoveď / Nastavenia / Screensaver | 2× DHT22 – zobrazujú sa simulované hodnoty (konflikt pinov s enkodérom) |
| 4 tlačidlá K1–K4 a rotary enkodér (prerušenia + debounce) | nastavenia sa po reštarte nezachovajú |
| Predpoveď z OpenWeather pre 71 okresných miest | |
| Zostavenie do krabičky, napájanie cez USB | |

## 🧩 Výstupy podľa SDLC / V-modelu
1. **Business požiadavky** – [Project Summary](../project-summary/index.md), [User Stories](../../projects/sdlc/01-Requirements/user-stories.md)
2. **Top Level Architecture** – [bloková schéma](../../projects/sdlc/03-Design/architecture-diagram.md)
3. **Solution Architecture** – [Hardvér](../../projects/sdlc/03-Design/hardware.md), [Schéma zapojenia](../../projects/sdlc/03-Design/wiring-diagram.md)
4. **Analysis** – [Feasibility Study](../../projects/sdlc/02-Analysis/feasibility-study.md)
5. **Design** – [Softvérové diagramy](../../projects/sdlc/03-Design/software-diagrams.md), [UI Mockups](../../projects/sdlc/03-Design/ui-mockups.md), [Data Model](../../projects/sdlc/03-Design/data-model.md)
6. **Implementation** – [Code Structure](../../projects/sdlc/04-Implementation/code-structure.md), firmware v `firmware/`
7. **Verification & Testing** – [Test Cases](../../projects/sdlc/05-Testing/test-cases.md), [Test Results](../../projects/sdlc/05-Testing/test-results.md)
8. **Operation** – [User Guide](../../projects/sdlc/08-Documentation/user-guide.md)

## 🏆 Finálny produkt
- Fyzický prototyp meteostanice v krabičke:

| Zhora | Z boku |
|---|---|
| ![Prototyp zhora](../../img/zariadenie-vrch.jpg) | ![Prototyp z boku](../../img/zariadenie-bok.jpg) |

- Repozitár: [github.com/zubajfilip/ST-420-METEOSTANICA](https://github.com/zubajfilip/ST-420-METEOSTANICA)
- Ukážka na prezentácii: živé demo zariadenia (K1 senzory → K2 predpoveď → K3 nastavenia → zmena mesta).

## 🧭 Porovnanie s Project Summary

| Plánované | Dodané |
|-----------|--------|
| 2× DHT22 dnu / vonku | senzory osadené, zatiaľ nefunkčné |
| Predpoveď cez API | ✅ OpenWeather, výber mesta v nastaveniach |
| TFT displej + ovládanie enkodérom a tlačidlami | ✅ |
| Rozšírenia (LDR, PIR, BMP280) | plán do budúcna |

## 🖥️ Prezentácia

📄 [Slajdy prezentácie (PDF)](./smart-meteostanica-st-420.pdf) – východisko, cieľová skupina, hardvér,
zapojenie, iterácie návrhu, obrazovky displeja a ďalší vývoj.

## 🎤 Návrh scenára (10–12 min)
1. Problém a cieľ (1 min)
2. Ukážka zariadenia naživo: K1 senzory → K2 predpoveď → K3 zmena mesta enkodérom (3 min)
3. Hardvér, zapojenie a iterácie návrhu V1–V5 (2 min)
4. Softvér: stavový diagram, prerušenie enkodéra (2 min)
5. Čo nefunguje, prečo a ako to opravíme (1 min)
6. Lessons learned a ďalšie kroky (1 min)
7. Q&A

## Navigácia
- [↩️ Späť](../index.md)
