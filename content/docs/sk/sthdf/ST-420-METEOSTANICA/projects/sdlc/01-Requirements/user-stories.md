---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.412968+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "f5be150b-fbac-40aa-bf05-b0d0b7431b55"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "User Stories"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Príbehy používateľov meteostanice."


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
tags: ["sdlc", "requirements"]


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

# 🧑‍🤝‍🧑 User Stories

| ID | Ako… | chcem… | aby… |
|----|------|--------|------|
| US-01 | používateľ ráno pri odchode | jedným pohľadom vidieť teplotu vonku | som vedel, ako sa obliecť |
| US-02 | používateľ | vidieť teplotu a vlhkosť dnu aj vonku naraz | som porovnal prostredie v izbe a vonku |
| US-03 | používateľ | stlačením tlačidla stiahnuť predpoveď | som vedel, aké počasie bude o pár hodín |
| US-04 | používateľ z iného mesta | v nastaveniach vybrať svoje okresné mesto | predpoveď zodpovedala mojej lokalite |
| US-05 | používateľ | aby sa displej po chvíli nečinnosti prepol na screensaver | displej zbytočne nesvietil |
| US-06 | maker / študent | jednoducho pridať ďalší senzor | som si stanicu rozšíril podľa seba |

## Diagram prípadov použitia
Kto a ako stanicu používa. Plné čiary = asociácia aktéra, čiarkované = «include» / «extend». Čiarkovaný prípad použitia je plánovaný.

![Diagram prípadov použitia](../../../img/diagramy/use-case.png)

<details>
<summary>Zdrojový kód diagramu (Mermaid) – Diagram prípadov použitia</summary>

```mermaid
flowchart LR
    U(["👤 Používateľ"])
    M(["🛠️ Maker / študent"])
    subgraph SYS["ESP32 Smart Meteostanica"]
        direction TB
        UC1(["UC1 Zobraziť teplotu a vlhkosť (K1)"])
        UC2(["UC2 Zobraziť predpoveď počasia (K2)"])
        UC4(["UC4 Stiahnuť predpoveď z API"])
        UC3(["UC3 Pripojiť sa na Wi-Fi"])
        UC9(["UC9 Prebudiť zo screensaveru"])
        UC5(["UC5 Otvoriť nastavenia (K3)"])
        UC6(["UC6 Zmeniť okresné mesto"])
        UC7(["UC7 Nastaviť screensaver"])
        UC8(["UC8 Potvrdiť výber (K4 / enkodér)"])
        UC10(["UC10 Nahrať firmware"])
    end
    API[["☁️ OpenWeather API"]]
    WIFI[["📶 Wi-Fi sieť"]]

    U --- UC1
    U --- UC2
    U --- UC9
    U --- UC5
    M --- UC10
    M -- "dedí od" --> U
    UC2 -. "«include»" .-> UC4
    UC4 -. "«include»" .-> UC3
    UC6 -. "«extend»" .-> UC5
    UC7 -. "«extend»" .-> UC5
    UC6 -. "«include»" .-> UC8
    UC7 -. "«include»" .-> UC8
    UC4 --- API
    UC3 --- WIFI

    classDef ext fill:#eeeeee,stroke:#888;
    class API,WIFI ext
```

</details>

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
