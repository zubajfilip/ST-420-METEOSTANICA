---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.415303+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "d8390c63-6e58-494d-b316-2112f23623cc"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Návrhové iterácie"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Zamietnuté koncepty V1–V4 a finálna verzia V5 meteostanice."


# 👥 AUTHORSHIP ------------------------------------------------------

# Hlavný autor – z globálneho configu
author: "Marek Vatrt"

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
tags: ["sdlc", "design", "iteracie"]


# 🌍 LOCALIZATION -----------------------------------------------------

# Jazyk dokumentu – doplní skript podľa štruktúry
locale: "sk"


# 🕒 LIFECYCLE --------------------------------------------------------

# Dátum vytvorenia – generuje skript
created: "2026-12-17 12:30"

# Dátum poslednej úpravy – dopĺňa človek
modified: "2026-12-17 12:30"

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
origin_repo: "zubajfilip/ST-420-METEOSTANICA"

# URL pôvodného repozitára
origin_repo_url: "https://github.com/zubajfilip/ST-420-METEOSTANICA"

# Commit pôvodu
origin_commit: "dc96c17"

# Branch pôvodu
origin_branch: ""

# Systém pôvodu (CAA/KNIFE/STHDF…)
origin_system: "CAA"

# Pôvodný autor
origin_author: "Marek Vatrt"

# Importovaný zdroj
origin_imported_from: "dokumentacia_iteracii-v5.html (Marek Vatrt)"

# Dátum importu
origin_import_date: "2026-12-17"


# 🧱 RESERVED ---------------------------------------------------------

fm_reserved1: ""
fm_reserved2: ""
---

<!-- SDLC_INSTANCE_ID: ST-420-METEOSTANICA -->

# 🧪 Návrhové iterácie

Kým sme sa dostali k aktuálnej verzii, zvažovali sme štyri rozšírenia. Všetky stavali na
rovnakom hardvérovom základe a všetky sme po rozbore zamietli. Finálna verzia (V5) je
„čistý baseline“ – kompaktná stolová stanica s káblovým zapojením.

## Spoločný základ (baseline)

| Časť | Riešenie |
|------|----------|
| Mikrokontrolér | ESP32 DevKit V1 – Wi-Fi, HTTPS a JSON |
| Displej | 2,8" SPI TFT 240×320 (ILI9341, knižnica `TFT_eSPI`) |
| Senzory | 2× DHT22 dnu / vonku (zatiaľ simulované v kóde) |
| Ovládanie | rotačný enkodér na prerušení + 4 tlačidlá |
| Dáta | OpenWeatherMap API |

## V1 – Anemometer a batéria ❌

![Náčrt V1 – stanica s vetromerom na stožiari a batériou](../../../img/iteracie/v1-anemometer-bateria.svg)

**Nápad:** pridať meranie rýchlosti vetra (anemometer) a vstavanú batériu, aby bola
stanica prenosná.

**Prečo nie:**
- Anemometer meria presne len na otvorenom, vyvýšenom mieste (strecha, stožiar). Bežná
  domácnosť takú montáž nespraví.
- Ďalšie káble z exteriéru a vyššia cena, pričom rýchlosť vetra už dodáva OpenWeather API
  (`wind.speed`).
- Farebný TFT a Wi-Fi majú vysoký odber, batéria by vydržala krátko. Stanica stojí na
  jednom mieste a aj tak by sa musela nabíjať zo siete.

## V2 – Univerzálny teplotný monitor s alarmami ❌

![Náčrt V2 – varovanie pri prekročení teplotného limitu](../../../img/iteracie/v2-teplotne-alarmy.svg)

**Nápad:** namiesto meteostanice univerzálny teplomer – používateľ si v menu nastaví
minimum a maximum a pri prekročení sa na displeji zobrazí varovanie.

**Prečo nie:**
- Rozmazal by sa účel produktu – nebolo by jasné, pre koho je.
- Zadávanie číselných limitov enkodérom, stavy alarmov, ukladanie nastavení a varovné
  obrazovky by výrazne predĺžili vývoj a skomplikovali ovládanie.

## V3 – Bezdrôtové senzory cez Bluetooth (BLE) ❌

![Náčrt V3 – dva BLE moduly s batériami namiesto káblov](../../../img/iteracie/v3-ble-senzory.svg)

**Nápad:** každý DHT22 na samostatnom malom module s BLE a batériou, aby sa senzory dali
umiestniť kamkoľvek bez káblov.

**Prečo nie:**
- Dva moduly navyše a dve batérie – viac hardvéru, ceny aj programovania.
- Bluetooth cez steny vypadáva, kábel je spoľahlivejší.
- Pri slabej batérii DHT22 meria nepresne a po vybití stanica úplne stratí údaje.

## V4 – Teplotný LED pásik ❌

![Náčrt V4 – dlhý LED pásik s farebnou škálou teploty](../../../img/iteracie/v4-led-pasik.svg)

**Nápad:** adresovateľný LED pásik ako farebná stupnica vonkajšej teploty – od bielej
(mráz, −10 °C) po červenú (horúčava, +40 °C).

**Prečo nie:**
- Pásik je pridlhý na kompaktné stolové zariadenie, používateľ by preň musel hľadať miesto.
- Displej, dva senzory, štyri tlačidlá a enkodér už obsadili väčšinu použiteľných GPIO.
- Teplotu prehľadne ukazuje TFT displej. Voľné piny sme radšej využili na praktickejšie
  ovládanie – rotačný enkodér.

## V5 – Čistý baseline ✅ (aktuálna verzia)

Finálne riešenie bez prídavných modulov: napájanie z USB, káblové prepojenie a kombinácia
lokálneho merania s online predpoveďou.

- **Senzory (`PAGE_SENSORS`):** dve karty OUTSIDE / INSIDE s teplotou a vlhkosťou, hodnoty sa
  prekresľujú bez blikania (DHT22 zatiaľ simulované cez `updateSimulatedSensors()`).
- **Predpoveď (`PAGE_WEATHER`):** 3 najbližšie trojhodinové intervaly z OpenWeatherMap –
  teplota, vlhkosť, pravdepodobnosť zrážok, vietor.
- **Nastavenia (`PAGE_SETTINGS`):** výber zo 71 okresných miest Slovenska a časovača šetriča
  (10 s / 20 s / 60 s / Off) enkodérom a tlačidlami.
- **Šetrič (`PAGE_SAVER`):** po nečinnosti pohyblivý nápis, prebudí ho ľubovoľný vstup.

Obrazovky: [🎨 UI Mockups](./ui-mockups.md).

## Zhrnutie

| Iterácia | Rozšírenie | Zamýšľaný prínos | Rozhodnutie |
|----------|------------|------------------|-------------|
| V1 | anemometer + batéria | vietor, prenosnosť | ❌ náročná montáž, vysoká spotreba |
| V2 | teplotné alarmy | univerzálne použitie | ❌ nejasný zákazník, zložité UI |
| V3 | BLE senzory | žiadne káble k DHT22 | ❌ moduly a batérie navyše, výpadky |
| V4 | LED pásik | farebná stupnica teploty | ❌ dĺžka, málo GPIO, prednosť enkodéru |
| V5 | čistý baseline | stabilita, kompaktnosť, nízka cena | ✅ finálne riešenie |

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
