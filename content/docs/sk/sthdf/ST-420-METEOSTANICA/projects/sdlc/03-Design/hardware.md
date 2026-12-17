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
guid: "1583f12c-84e0-47a8-b6cc-9dd46bbc49e4"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Hardvér zariadenia"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Súčiastky, fotky, pinout a napájanie prototypu ESP32 Smart Meteostanice."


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
tags: ["sdlc", "esp32", "hardware"]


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


# 🔩 Hardvér zariadenia

Táto stránka popisuje **reálne postavený prototyp** ESP32 Smart Meteostanice
(stav december 2026, firmware `firmware/temp_kodik/temp_kodik.ino`).

## 📸 Fotky prototypu

| Pohľad zhora – displej vo veku | Pohľad z boku – tlačidlá a enkodér |
|---|---|
| ![Prototyp zhora: 2.8" TFT displej osadený vo veku krabičky](../../../img/zariadenie-vrch.jpg) | ![Prototyp z boku: 4-tlačidlový modul K1–K4, rotary enkodér a ESP32 vo vnútri](../../../img/zariadenie-bok.jpg) |

Na fotkách je vidieť:

- **Krabička:** priesvitná plastová dóza s ružovým vekom. Vo veku je vyrezaný otvor
  pre displej, displej je priskrutkovaný štyrmi skrutkami.
- **Displej:** 2.8" SPI TFT modul (červená doska, radič ILI9341, slot na SD kartu),
  orientácia na šírku.
- **Tlačidlá:** zelený 4-tlačidlový modul s popisom `K1 K2 K3 K4 GND`, priskrutkovaný
  zvonku na bočnú stenu. Káble (žltý, oranžový, zelený, modrý + čierny GND) idú cez
  otvor do vnútra, spoj je izolovaný čiernou páskou.
- **Rotary enkodér:** na pravej strane, upevnený matičkou cez stenu dózy, hriadeľ
  s plôškou (D-shaft) trčí von.
- **ESP32 doska:** vo vnútri krabičky (cez priesvitnú stenu vidno lištu pinov).
- **Napájanie:** USB kábel vychádza z ľavej strany krabičky.

### Ovládanie (4 tlačidlá + enkodér)

| Ovládací prvok | Funkcia |
|----------------|---------|
| **K1** | teplota a vlhkosť vonku a vnútri (2× DHT22) |
| **K2** | predpoveď počasia z OpenWeather API pre okresné mesto nastavené v Settings |
| **K3** | Settings – enkodérom sa vyberá jedno z 2 nastavení: okresné mesto a čas screensaveru |
| **K4** | **potvrdenie** – v Settings potvrdí / uloží výber (rovnako ako stlačenie enkodéra), zo screensaveru vráti na obrazovku senzorov |
| **Enkodér – otáčanie** | pohyb v menu Settings, prebudenie zo screensaveru |
| **Enkodér – stlačenie** | potvrdenie v Settings (to isté ako K4) |

## 🧾 Zoznam súčiastok (BOM)

| # | Súčiastka | Typ / parametre | Ks | Pripojenie | Stav |
|---|-----------|-----------------|----|------------|------|
| 1 | Mikrokontrolér | ESP32 DevKit (ESP32-WROOM-32), 38-pin, **USB-C**, Wi-Fi 2.4 GHz, 3.3 V logika | 1 | – | ✅ osadené |
| 2 | Displej | 2.8" TFT 240×320, ILI9341, SPI | 1 | SPI (GPIO 18/23 + 2/4/15) | ✅ osadené |
| 3 | Tlačidlá | modul 4× mikrospínač K1–K4, spoločná GND | 1 | GPIO 0/16/17/5 | ✅ osadené |
| 4 | Rotary enkodér | inkrementálny s tlačidlom (KY-040 / EC11) | 1 | GPIO 25/26/33 | ✅ osadené |
| 5 | Krabička | plastová dóza s vekom | 1 | – | ✅ |
| 6 | Káble | dupont / prepojovacie vodiče, izolačná páska, skrutky M3 | – | – | ✅ |
| 7 | Napájanie | USB-C kábel + 5 V adaptér alebo PC | 1 | USB-C na doske ESP32 | ✅ |
| 8 | Senzor teploty a vlhkosti | DHT22 (AM2302), 1× dnu, 1× vonku | 2 | jednovodičová zbernica | ⚠️ súčasť zariadenia, ale zatiaľ nefungujú (firmware zobrazuje simulované hodnoty) |

### Orientačné ceny

| Súčiastka | Odhad ceny |
|-----------|-----------:|
| ESP32 DevKit (USB-C) | 8 € |
| 2.8" SPI TFT ILI9341 | 10 € |
| 4-tlačidlový modul | 2 € |
| Rotary enkodér | 2 € |
| 2× DHT22 | 8 € |
| Krabička, breadboard, káble, skrutky | 5 € |
| **Spolu** | **35 €** |

Ceny sú orientačné podľa bežných e-shopov (AliExpress / SK predajcovia).

## 📌 Priradenie pinov (pinout)

| Periféria | Pin periférie | ESP32 | Režim vo firmvéri |
|-----------|---------------|-------|-------------------|
| TFT | VCC | 3V3 | napájanie |
| TFT | GND | GND | – |
| TFT | CS | GPIO 2 | SPI chip select |
| TFT | RESET | GPIO 4 | reset displeja |
| TFT | DC (RS) | GPIO 15 | data/command |
| TFT | SDI (MOSI) | GPIO 23 | VSPI MOSI |
| TFT | SCK | GPIO 18 | VSPI SCK |
| TFT | LED | 3V3 | podsvietenie stále zapnuté |
| TFT | SDO (MISO), T_* (dotyk) | nezapojené | – |
| Tlačidlo K1 | K1 | GPIO 0 | `INPUT_PULLUP`, aktívne v nule |
| Tlačidlo K2 | K2 | GPIO 16 | `INPUT_PULLUP` |
| Tlačidlo K3 | K3 | GPIO 17 | `INPUT_PULLUP` |
| Tlačidlo K4 (potvrdiť) | K4 | GPIO 5 | `INPUT_PULLUP` |
| Tlačidlá | GND | GND | spoločná zem |
| Enkodér | CLK | GPIO 25 | `INPUT_PULLUP` + prerušenie `CHANGE` |
| Enkodér | DT | GPIO 26 | `INPUT_PULLUP` |
| Enkodér | SW | GPIO 33 | `INPUT_PULLUP` (stlačenie = potvrdiť) |
| Enkodér | + | 3V3 | napájanie |
| Enkodér | GND | GND | – |

Piny displeja v `temp_kodik.ino` nie sú v kóde – knižnica TFT_eSPI ich berie zo súboru
`User_Setup.h`. Nastavenie je **overené na zariadení**: `TFT_CS 2`, `TFT_RST 4`,
`TFT_DC 15`, `TFT_MOSI 23`, `TFT_SCLK 18`, napájanie displeja (VCC aj LED) je na **3V3**.


Zapojenie je nakreslené na stránke [🔌 Schéma zapojenia](./wiring-diagram.md).

## ⚡ Napájanie

- Celé zariadenie je napájané z **USB (5 V)** cez dosku ESP32.
- Stabilizátor na doske ESP32 vyrába **3,3 V**. Z pinu 3V3 ide jeden vodič na napájaciu
  lištu breadboardu a z nej sa napája enkodér (`+`) aj displej (`VCC` a podsvietenie `LED`).
- Každá skupina periférií má vlastný GND pin ESP32: GND_1 enkodér, GND_2 tlačidlá,
  GND_3 displej. Všetky tri GND piny sú teda obsadené – ďalšie súčiastky berú zem z breadboardu.
- Odhad spotreby: ESP32 s Wi-Fi ~80–240 mA v špičke, TFT s podsvietením ~50–80 mA.
  Bežný 5 V / 1 A USB adaptér stačí.

## ⚠️ Známe obmedzenia hardvéru

- **GPIO 0** (K1) je boot pin: ak je K1 stlačené počas resetu, ESP32 prejde do
  režimu nahrávania firmvéru.
- **GPIO 2, 5 a 15** sú tiež strapping piny. Aktuálne zapojenie funguje, ale pri
  ďalších úpravách na ne nepripájať nič, čo ich pri štarte drží v opačnej úrovni.
- **DHT22 nefungujú** v aktuálnej verzii: v `kodik.ino` boli na GPIO 25/26, ktoré
  teraz používa enkodér. Pre DHT22 sú rezervované voľné piny **GPIO 21 (vonku) a GPIO 22 (dnu)**,
  napájanie 3,3 V a GND z breadboardu, pull-up rezistor 10 kΩ na dátovom vodiči.
- Krabička nie je vodotesná – senzor „vonku“ musí byť na kábli mimo krabičky.

## 🔭 Rozšírenia (plán)

| Rozšírenie | Účel | Odhad ceny |
|------------|------|------------|
| 2× DHT22 | reálne meranie dnu / vonku (GPIO 21 / 22) | ~2× 4 € |
| 3D tlačený kryt (PETG) | kompaktné stolové puzdro namiesto dózy | ~3 € materiál |
| LDR fotorezistor | stlmenie displeja v tme | ~0,50 € |
| PIR senzor | zapnúť displej len pri pohybe | ~1,50 € |
| BMP280 | tlak vzduchu, lokálna predpoveď | ~2 € |

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
