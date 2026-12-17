---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.416493+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "591e2e41-39d4-42d7-a336-5b1f04bebc62"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Architecture Diagram"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Bloková schéma ESP32 Smart Meteostanice."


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
tags: ["sdlc", "esp32", "architecture"]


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


# 🏗️ Architecture Diagram

## Popis
- **ESP32 (mikrokontrolér + Wi-Fi)** je centrom celého systému.
- **Vstupy:** 2× DHT22 (interiér / exteriér – teplota a vlhkosť), 4× tlačidlo
  (prepínanie stránok, API, nastavenia, potvrdenie), otočný enkodér (navigácia v menu).
- **Výstup:** farebný TFT LCD displej (teploty, vlhkosť, predpoveď).
- **Online dáta:** OpenWeather API cez Wi-Fi (HTTPS, JSON).
- **Budúci rozvoj (prerušované):** LDR (svetlo), PIR (pohyb), BMP280 (tlak), senzor rýchlosti vetra.

## Bloková schéma (Mermaid)

Plné čiary = súčasti, ktoré sú v prototype zapojené a fungujú. Prerušované = plánované
alebo rozpracované.

![Bloková schéma](../../../img/diagramy/blokova-schema.png)

<details>
<summary>Zdrojový kód diagramu (Mermaid) – Bloková schéma</summary>

```mermaid
flowchart LR
    subgraph IN["Vstupy"]
        KEY["4-tlačidlový modul<br/>K1–K4"]
        ENC["Rotary enkodér<br/>CLK / DT / SW"]
        DHT_IN["DHT22 dnu"]
        DHT_OUT["DHT22 vonku"]
    end

    subgraph CORE["Riadenie"]
        ESP["ESP32 DevKit<br/>firmware temp_kodik"]
    end

    subgraph OUT["Výstupy"]
        TFT["TFT 2.8″ ILI9341<br/>320×240"]
    end

    subgraph NET["Internet"]
        WIFI["Wi-Fi router"]
        OW["OpenWeather API<br/>/data/2.5/forecast"]
    end

    PWR["USB 5 V"] --> ESP
    KEY -- "GPIO 0/16/17/5" --> ESP
    ENC -- "GPIO 25/26/33, ISR" --> ESP
    ESP -- "SPI (VSPI)" --> TFT
    ESP <-- "HTTPS / JSON" --> WIFI
    WIFI <--> OW

    DHT_IN -.-> ESP
    DHT_OUT -.-> ESP

    subgraph FUT["Budúce rozšírenia"]
        LDR["LDR"]
        PIR["PIR"]
        BMP["BMP280"]
    end
    FUT -.-> ESP
```

</details>

Ďalšie diagramy: [🔌 Schéma zapojenia](./wiring-diagram.md) ·
[🔀 Softvérové diagramy](./software-diagrams.md) · [🔩 Hardvér](./hardware.md)

## Deployment diagram
Kde beží ktorý softvér a ako spolu zariadenia komunikujú – od počítača vývojára cez ESP32 až po OpenWeather API.

![Deployment diagram](../../../img/diagramy/deployment.png)

<details>
<summary>Zdrojový kód diagramu (Mermaid) – Deployment diagram</summary>

```mermaid
flowchart LR
    subgraph PC["💻 Počítač vývojára «device»"]
        IDE["Arduino IDE 2.x"]
        SRC["temp_kodik.ino<br/>User_Setup.h"]
        IDE --- SRC
    end
    subgraph ESP["🔲 ESP32 DevKit «device»"]
        RT["Arduino core for ESP32<br/>(FreeRTOS)"]
        BIN["firmware<br/>temp_kodik.ino.bin"]
        RT --- BIN
    end
    subgraph PERIF["Periférie v krabičke"]
        TFT["TFT 2.8″ ILI9341"]
        KEY["Tlačidlá K1–K4"]
        ENC["Rotary enkodér"]
    end
    ROUTER["📶 Wi-Fi router «device»"]
    OWM["☁️ api.openweathermap.org<br/>/data/2.5/forecast"]
    GH["🐙 GitHub<br/>ST-420-METEOSTANICA"]

    PC -- "USB-C serial<br/>nahratie firmvéru, 115200 Bd" --> ESP
    ESP -- "SPI" --> TFT
    KEY -- "GPIO 0/16/17/5" --> ESP
    ENC -- "GPIO 25/26/33" --> ESP
    ESP <-- "Wi-Fi 2.4 GHz" --> ROUTER
    ROUTER <-- "HTTPS / internet" --> OWM
    PC <-- "git over HTTPS" --> GH

    classDef hw fill:#dbeafe,stroke:#3b82f6;
    classDef sw fill:#dcfce7,stroke:#16a34a;
    classDef ext fill:#eeeeee,stroke:#888;
    class TFT,KEY,ENC,ROUTER hw
    class IDE,SRC,RT,BIN sw
    class OWM,GH ext
```

</details>

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
