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
guid: "88a2e105-da1e-4963-b1a2-292f4d05e58e"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Postup zostavenia a spustenia"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Krok za krokom: zapojenie, nastavenie Arduino IDE a TFT_eSPI, nahratie firmvéru, montáž do krabičky a test."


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
tags: ["sdlc", "esp32", "how-to"]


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


# 🛠️ Postup zostavenia a spustenia

Návod krok za krokom, ako postaviť a rozbehať meteostanicu v podobe aktuálneho
prototypu (firmware `firmware/temp_kodik/temp_kodik.ino`).

![Prototyp z boku](../../../img/zariadenie-bok.jpg)

## Prehľad postupu

![Postup zostavenia – prehľad krokov](../../../img/diagramy/postup-zostavenia.png)

<details>
<summary>Zdrojový kód diagramu (Mermaid) – postup zostavenia</summary>

```mermaid
flowchart TD
    A[1. Príprava súčiastok a nástrojov] --> B[2. Test zapojenia na breadboarde]
    B --> C[3. Inštalácia Arduino IDE a knižníc]
    C --> D[4. Nastavenie TFT_eSPI User_Setup.h]
    D --> E[5. Doplnenie Wi-Fi a API kľúča]
    E --> F[6. Nahratie firmvéru do ESP32]
    F --> G{7. Funguje displej,<br/>tlačidlá a enkodér?}
    G -- nie --> H[Kontrola zapojenia a pinov<br/>Serial Monitor 115200]
    H --> F
    G -- áno --> I[8. Montáž do krabičky]
    I --> J[9. Záverečný test – test cases]
```

</details>

## 1. Súčiastky a nástroje

| Súčiastka | Ks |
|-----------|----|
| ESP32 DevKit | 1 |
| 2.8" SPI TFT displej ILI9341 (240×320) | 1 |
| 4-tlačidlový modul K1–K4 | 1 |
| Rotary enkodér s tlačidlom | 1 |
| DHT22 (voliteľne – zatiaľ nefunkčné) | 2 |
| Prepojovacie káble (dupont), USB kábel | – |
| Plastová krabička s vekom, skrutky M3, matica pre enkodér | – |

**Nástroje:** nôž / vrták na otvory do krabičky, skrutkovač, izolačná páska,
počítač s USB.

Podrobný zoznam a pinout: [🔩 Hardvér zariadenia](../03-Design/hardware.md).

## 2. Zapojenie (najprv na breadboarde)

Zapoj podľa [🔌 Schémy zapojenia](../03-Design/wiring-diagram.md):

1. **Displej:** VCC → 3V3, GND → GND, CS → GPIO 2, RESET → GPIO 4, DC → GPIO 15,
   SDI → GPIO 23, SCK → GPIO 18, LED (podsvietenie) → 3V3.
2. **Tlačidlá:** K1 → GPIO 0, K2 → GPIO 16, K3 → GPIO 17, K4 → GPIO 5, GND → GND.
3. **Enkodér:** CLK → GPIO 25, DT → GPIO 26, SW → GPIO 33, + → 3V3, GND → GND.

> ⚠️ Všetko napájaj z **3V3**, nie z 5 V – vstupy ESP32 nie sú 5 V tolerantné.
> Odporúčame najprv odskúšať na breadboarde a až potom montovať do krabičky.

## 3. Arduino IDE a knižnice

1. Nainštaluj [Arduino IDE 2.x](https://www.arduino.cc/en/software).
2. *Boards Manager* → nainštaluj **esp32 by Espressif Systems**.
3. *Library Manager* → nainštaluj **TFT_eSPI** a **ArduinoJson**.

## 4. Nastavenie displeja (TFT_eSPI)

Knižnica TFT_eSPI berie piny zo súboru `User_Setup.h` v priečinku knižnice
(`Documents/Arduino/libraries/TFT_eSPI/User_Setup.h`). Nastav v ňom:

```cpp
#define ILI9341_2_DRIVER
#define TFT_MOSI 23
#define TFT_SCLK 18
#define TFT_CS    2
#define TFT_DC   15
#define TFT_RST   4
```

> ✅ Tieto hodnoty sú overené na našom zariadení. Ak zapojíš displej na iné piny,
> uprav ich v `User_Setup.h` aj v tabuľke na stránke Hardvér.

## 5. Wi-Fi a API kľúč

1. Zaregistruj sa na [openweathermap.org](https://openweathermap.org/api) a vytvor bezplatný API kľúč.
2. V `temp_kodik.ino` v sekcii `USER SETTINGS` nahraď:
   ```cpp
   const char* WIFI_SSID           = "YOUR_WIFI_SSID";
   const char* WIFI_PASSWORD       = "YOUR_WIFI_PASSWORD";
   const char* OPENWEATHER_API_KEY = "YOUR_OPENWEATHER_API_KEY";
   ```
3. ⚠️ Súbor s vyplnenými údajmi **necommituj** do repozitára.

## 6. Nahratie firmvéru

1. Pripoj ESP32 cez USB.
2. *Tools → Board* → **ESP32 Dev Module**, *Tools → Port* → port dosky.
3. Klikni **Upload**. Ak sa nahrávanie nespustí, podrž na doske tlačidlo **BOOT**,
   kým sa nezačne zapisovať.
4. **Nedrž K1** počas resetu – je na GPIO 0 (boot pin).

## 7. Prvé spustenie a kontrola

1. Otvor *Serial Monitor* (115200 baud) – vypíše `Ready. Initial CLK=1 DT=1`.
2. Na displeji sa zobrazí stránka **WEATHER STATION** s kartami OUTSIDE / INSIDE.
3. Otoč enkodérom – v Serial Monitore sa objaví `Encoder step: +1` / `-1`.
4. Stlač **K2** – stanica sa pripojí na Wi-Fi a ukáže predpoveď pre zvolené mesto.
5. Stlač **K3** – otvoria sa Nastavenia, enkodérom vyber položku, K4 potvrdí.

| Problém | Riešenie |
|---------|----------|
| biely / čierny displej | skontroluj `User_Setup.h` (driver, piny) a napájanie 3V3 |
| enkodér skáče o 2 položky alebo opačne | prehoď CLK a DT, skontroluj GND |
| „WiFi connection failed“ | SSID/heslo, sieť musí byť 2,4 GHz |
| „OpenWeather HTTP error: 401“ | neplatný alebo ešte neaktivovaný API kľúč (aktivácia môže trvať pár hodín) |
| ESP32 sa po resete nespustí | niečo drží GPIO 0/2/15 v zlej úrovni – odpoj tlačidlá a skús znova |

## 8. Montáž do krabičky

1. Do veka vyrež obdĺžnikový otvor pre displej a vyvŕtaj 4 diery na skrutky M3.
   Displej priskrutkuj zospodu tak, aby obrazovka bola zarovno s vekom.
2. Na bočnú stenu vyvŕtaj otvor pre hriadeľ enkodéra a upevni ho maticou.
3. Vedľa enkodéra priskrutkuj modul tlačidiel; káble prevleč cez malý otvor
   dovnútra a spoj izoluj páskou.
4. Na protiľahlú stranu vyreš otvor pre USB kábel.
5. Dosku ESP32 prilep na dno krabičky **tavným lepidlom** (lepidlo na spodnú stranu
   dosky, nie na piny ani na USB-C konektor). Lepidlo zároveň izoluje spodok dosky.
6. USB-C konektor dosky nasmeruj k otvoru pre kábel, aby sa dal kábel zasunúť zvonku
   bez otvárania krabičky.

## 9. Záverečný test

Prejdi testovacie scenáre z [🧪 Test Cases](../05-Testing/test-cases.md) a výsledky
zapíš do [📊 Test Results](../05-Testing/test-results.md).

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
