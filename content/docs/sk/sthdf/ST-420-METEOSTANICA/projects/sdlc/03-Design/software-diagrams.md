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
guid: "9c836208-b132-4597-8a95-57f34755cd47"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Softvérové diagramy"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Stavový diagram obrazoviek, tok loop(), ISR enkodéra a sekvencia sťahovania predpovede."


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
tags: ["sdlc", "esp32", "firmware", "mermaid"]


# 🌍 LOCALIZATION -----------------------------------------------------

# Jazyk dokumentu – doplní skript podľa štruktúry
locale: "sk"


# 🕒 LIFECYCLE --------------------------------------------------------

# Dátum vytvorenia – generuje skript
created: "2026-12-15 11:40"

# Dátum poslednej úpravy – dopĺňa človek
modified: "2026-12-15 11:40"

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


# 🔀 Softvérové diagramy (firmware)

Diagramy popisujú správanie aktuálneho firmvéru `firmware/temp_kodik/temp_kodik.ino`.
Všetky sú v Mermaid formáte – GitHub ich vykreslí priamo v náhľade súboru.

## 1. Stavový diagram obrazoviek

Premenná `currentPage` (enum `Page`) určuje, ktorá obrazovka je aktívna.

```mermaid
stateDiagram-v2
    [*] --> SENSORS : setup()

    SENSORS --> WEATHER : K2 (fetch OK)
    SENSORS --> ERROR : K2 (fetch zlyhal)
    SENSORS --> SETTINGS : K3

    WEATHER --> SENSORS : K1
    WEATHER --> WEATHER : K2 obnoviť
    WEATHER --> ERROR : K2 (obnova zlyhala)
    WEATHER --> SETTINGS : K3

    ERROR --> SENSORS : K1
    ERROR --> WEATHER : K2 opakovať (OK)
    ERROR --> SETTINGS : K3

    SETTINGS --> SENSORS : K1
    SETTINGS --> WEATHER : K2 (OK)
    SETTINGS --> ERROR : K2 (chyba)
    SETTINGS --> SETTINGS : enkodér / K4

    SENSORS --> SAVER : nečinnosť ≥ timeout
    WEATHER --> SAVER : nečinnosť ≥ timeout
    SETTINGS --> SAVER : nečinnosť ≥ timeout
    ERROR --> SAVER : nečinnosť ≥ timeout

    SAVER --> SENSORS : K1 / K4 / SW / otočenie
    SAVER --> WEATHER : K2
    SAVER --> SETTINGS : K3
```

Timeout screensaveru sa nastavuje v Nastaveniach: 10 s, 20 s (predvolené), 60 s alebo Off.

## 2. Podmenu Nastavení

```mermaid
stateDiagram-v2
    [*] --> MAIN_LIST : K3

    state MAIN_LIST {
        [*] --> Mesto
        Mesto --> Screensaver : otočenie
        Screensaver --> Mesto : otočenie
    }

    MAIN_LIST --> EDIT_VALUE : K4 / SW
    EDIT_VALUE --> EDIT_VALUE : otočenie (posun kurzora)
    EDIT_VALUE --> MAIN_LIST : K4 / SW (uloží výber)
```

- **Okresné mesto:** 12 miest (Bratislava … Michalovce), použije sa pri sťahovaní predpovede.
- **Screensaver:** 10 s / 20 s / 60 s / Off.
- Nastavenia sú len v RAM – po reštarte sa vrátia na predvolené hodnoty.

## 3. Hlavná slučka `loop()`

```mermaid
flowchart TD
    A([loop začiatok]) --> B[Prečítaj K1–K4 a SW<br/>s debounce 35 ms]
    B --> C[Vyber 1 krok enkodéra<br/>z fronty encStepQueue]
    C --> D{Bola nejaká aktivita?}
    D -- áno --> E[lastActivityMs = millis]
    D -- nie --> F
    E --> F{K1?}
    F -- áno --> F1[Simuluj senzory<br/>drawSensorPage]
    F -- nie --> G
    F1 --> G{K2?}
    G -- áno --> G1[showWeather<br/>Wi-Fi + HTTPS + JSON]
    G -- nie --> H
    G1 --> H{K3?}
    H -- áno --> H1[openSettingsPage]
    H -- nie --> I
    H1 --> I{K4 alebo SW?}
    I -- áno, SETTINGS --> I1[handleSettingsConfirm]
    I -- áno, SAVER --> I2[drawSensorPage]
    I -- nie --> J
    I1 --> J
    I2 --> J{Otočenie enkodéra?}
    J -- áno, SETTINGS --> J1[handleSettingsRotation]
    J -- áno, SAVER --> J2[drawSensorPage]
    J -- nie --> K
    J1 --> K
    J2 --> K{SENSORS a uplynulo 2,5 s?}
    K -- áno --> K1[Aktualizuj hodnoty na kartách]
    K -- nie --> L
    K1 --> L{Nečinnosť ≥ timeout?}
    L -- áno --> L1[enterScreenSaver]
    L -- nie --> M
    L1 --> M{Stránka SAVER?}
    M -- áno --> M1[animateScreenSaver]
    M -- nie --> N
    M1 --> N[delay 2 ms]
    N --> A
```

## 4. Prerušenie enkodéra (ISR)

```mermaid
flowchart TD
    S([zmena na CLK → encoderISR]) --> T{od poslednej zmeny<br/>uplynulo ≥ 2,5 ms?}
    T -- nie --> X([koniec – zákmit])
    T -- áno --> U[prečítaj CLK a DT]
    U --> V{CLK sa zmenil oproti<br/>lastStableClk?}
    V -- nie --> X
    V -- áno --> W[ulož lastStableClk a čas]
    W --> Y{CLK == LOW?<br/>zostupná hrana}
    Y -- nie --> X
    Y -- áno --> Z{DT == HIGH?}
    Z -- áno --> P[encStepQueue += 1]
    Z -- nie --> Q[encStepQueue -= 1]
    P --> X
    Q --> X
```

Fronta `encStepQueue` je chránená `portMUX` (critical section), `loop()` z nej
vyberá jeden krok za prechod, takže sa žiadne otočenie nestratí ani počas prekresľovania.

## 5. Sťahovanie predpovede (sekvenčný diagram)

```mermaid
sequenceDiagram
    actor U as Používateľ
    participant FW as ESP32 firmware
    participant WIFI as Wi-Fi router
    participant OW as OpenWeather API

    U->>FW: stlačí K2
    FW->>FW: kontrola API kľúča
    alt Wi-Fi nie je pripojená
        FW->>WIFI: WiFi.begin(SSID, heslo)
        WIFI-->>FW: pripojené (max. 15 s)
    end
    FW->>FW: obrazovka „Downloading forecast…“
    FW->>OW: HTTPS GET /data/2.5/forecast?q=<mesto>,SK&units=metric&cnt=3
    alt HTTP 200
        OW-->>FW: JSON (3 periódy po 3 h)
        FW->>FW: filtrovaný parsing (ArduinoJson)
        FW-->>U: stránka WEATHER: čas, teplota, popis, vlhkosť, dážď %, vietor
    else chyba (Wi-Fi / HTTP / JSON)
        FW-->>U: stránka ERROR s popisom chyby
    end
```

## 6. Dátový tok

```mermaid
flowchart LR
    subgraph Vstupy
        BTN["K1–K4"]
        ENC["Enkodér + SW"]
        SENS["Senzory<br/>(zatiaľ simulované)"]
        API["OpenWeather API"]
    end
    subgraph Stav["Stav v RAM"]
        PAGE["currentPage"]
        SET["selectedCityIndex<br/>selectedSaverIndex"]
        VAL["outsideTemp / insideTemp<br/>vlhkosť"]
        FC["forecast[3]"]
    end
    subgraph Výstup
        TFT["TFT displej 320×240"]
        SER["Serial 115200<br/>(ladenie)"]
    end
    BTN --> PAGE
    ENC --> SET
    ENC --> PAGE
    SENS --> VAL
    SET --> API
    API --> FC
    PAGE --> TFT
    VAL --> TFT
    FC --> TFT
    SET --> TFT
    ENC --> SER
```

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
