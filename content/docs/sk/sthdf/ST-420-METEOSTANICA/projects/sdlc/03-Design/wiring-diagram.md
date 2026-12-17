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
guid: "524888d8-61bd-44fe-8196-d3f5bba7bfe3"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Schéma zapojenia"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Nákres a Mermaid diagram zapojenia ESP32, TFT displeja, tlačidiel a enkodéra."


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
tags: ["sdlc", "esp32", "wiring"]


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


# 🔌 Schéma zapojenia

Zapojenie aktuálneho prototypu (firmware `temp_kodik.ino`). Podrobná tabuľka pinov
je na stránke [🔩 Hardvér zariadenia](./hardware.md).

## Nákres zapojenia

![Schéma zapojenia ESP32, TFT displeja, 4-tlačidlového modulu a enkodéra](../../../img/schema-zapojenia.svg)

> Nákres je vektorový (`img/schema-zapojenia.svg`), dá sa upravovať v Inkscape alebo
> v ľubovoľnom textovom editore.

## Mapovanie pinov a rozvod napájania

Prehľadná schéma od Mareka Vatrta: napájanie 3,3 V ide cez lištu breadboardu, každá skupina
periférií má vlastný GND pin ESP32.

![Schéma zapojenia a mapovanie pinov ESP32](../../../img/diagramy/pinout-esp32.svg)

| Skupina | Napájanie | Zem | Signály |
|---------|-----------|-----|---------|
| Rotačný enkodér | `+` z breadboardu 3,3 V | GND_1 | CLK → G25 (ISR), DT → G26, SW → G33 |
| 4× tlačidlá | – (spínajú proti zemi) | GND_2 | K1 → G0, K2 → G16, K3 → G17, K4 → G5 |
| TFT displej | VCC a LED z breadboardu 3,3 V | GND_3 | CS → G2, RES → G4, DC → G15, MOSI → G23, SCK → G18 |

> ⚠️ **K1 je na G0** (strapping pin) – pri zapnutí alebo resete ho nedržať stlačené, inak
> ESP32 naštartuje do režimu nahrávania firmvéru.

## Zapojenie ako diagram (Mermaid)

![Zapojenie ESP32 a periférií](../../../img/diagramy/zapojenie-mermaid.png)

<details>
<summary>Zdrojový kód diagramu (Mermaid) – Zapojenie ESP32 a periférií</summary>

```mermaid
flowchart LR
    USB["🔌 USB 5 V"] --> ESP

    subgraph ESP["ESP32 DevKit"]
        direction TB
        V33["3V3"]
        GND["GND"]
        G2["GPIO 2"]
        G4["GPIO 4"]
        G15["GPIO 15"]
        G23["GPIO 23 MOSI"]
        G18["GPIO 18 SCK"]
        G0["GPIO 0"]
        G16["GPIO 16"]
        G17["GPIO 17"]
        G5["GPIO 5"]
        G25["GPIO 25"]
        G26["GPIO 26"]
        G33["GPIO 33"]
    end

    subgraph TFT["TFT 2.8&quot; ILI9341"]
        T_VCC["VCC"]
        T_GND["GND"]
        T_CS["CS"]
        T_RST["RESET"]
        T_DC["DC"]
        T_SDI["SDI"]
        T_SCK["SCK"]
        T_LED["LED"]
    end

    subgraph KEY["Modul tlačidiel"]
        K1["K1"]
        K2["K2"]
        K3["K3"]
        K4["K4"]
        K_GND["GND"]
    end

    subgraph ENC["Rotary enkodér"]
        E_CLK["CLK"]
        E_DT["DT"]
        E_SW["SW"]
        E_P["+"]
        E_GND["GND"]
    end

    V33 --- T_VCC
    V33 --- T_LED
    GND --- T_GND
    G2 --- T_CS
    G4 --- T_RST
    G15 --- T_DC
    G23 --- T_SDI
    G18 --- T_SCK

    G0 --- K1
    G16 --- K2
    G17 --- K3
    G5 --- K4
    GND --- K_GND

    G25 --- E_CLK
    G26 --- E_DT
    G33 --- E_SW
    V33 --- E_P
    GND --- E_GND
```

</details>

## Princíp zapojenia tlačidiel

Každé tlačidlo spája svoj pin so zemou. Na strane ESP32 je zapnutý interný pull-up,
takže v pokoji pin číta `HIGH` a pri stlačení `LOW`. Netreba žiadne externé rezistory.

![Princíp zapojenia tlačidiel](../../../img/diagramy/zapojenie-tlacidla.png)

<details>
<summary>Zdrojový kód diagramu (Mermaid) – Princíp zapojenia tlačidiel</summary>

```mermaid
flowchart LR
    PU["interný pull-up<br/>~45 kΩ na 3,3 V"] --> PIN["GPIO (K1–K4, SW)"]
    PIN --> BTN["tlačidlo"] --> G["GND"]
    PIN -. "číta HIGH = pustené<br/>LOW = stlačené" .-> FW["firmware<br/>debounce 35 ms"]
```

</details>

## Enkodér – kvadratúrny signál

Pri otáčaní enkodér generuje na CLK a DT dva obdĺžnikové signály posunuté o štvrť periódy.
Firmware reaguje na zostupnú hranu CLK a podľa úrovne DT určí smer:

| Otočenie | Pri zostupnej hrane CLK je DT | Krok |
|----------|-------------------------------|------|
| v smere hodín | `HIGH` | +1 |
| proti smeru hodín | `LOW` | −1 |

Podrobnosti: [KNIFE – Spoľahlivý rotary encoder na ESP32](../../../students/knowledge-contribution/index.md).

## Plánované doplnenie (DHT22)

![Plánované zapojenie DHT22](../../../img/diagramy/zapojenie-planovane.png)

<details>
<summary>Zdrojový kód diagramu (Mermaid) – Plánované zapojenie DHT22</summary>

```mermaid
flowchart LR
    ESP["ESP32"]
    D1["DHT22 dnu"]
    D2["DHT22 vonku<br/>(na kábli von z okna)"]

    ESP -- "GPIO 22 + 10 kΩ pull-up" --- D1
    ESP -- "GPIO 21 + 10 kΩ pull-up" --- D2
    BB["breadboard 3,3 V a GND"] -. "napájanie" .-> D1
    BB -. "napájanie" .-> D2
```

</details>

> ℹ️ Piny pre DHT22 sú **rezervované** (CR-01): GPIO 21 vonku, GPIO 22 dnu. Sú voľné
> a nie sú to strapping piny. Napájanie 3,3 V a GND idú z breadboardu, lebo všetky tri
> GND piny ESP32 sú už obsadené.

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
