---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.287363+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "83ea7310-5d6e-4d23-aba0-b2394a88111e"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Project Summary – ESP32 Smart Meteostanica"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Zhrnutie tímového projektu smart meteostanice na ESP32."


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
tags: ["sthdf", "esp32", "iot", "project-summary"]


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


# 📝 Project Summary – ESP32 Smart Meteostanica

## 🔖 Identifikácia
## 1️⃣ Názov projektu
- **Názov projektu:** ESP32 Smart Meteostanica (`PRJ_420_SmartMeteostanica_ST_420`)
- **Stručný popis:** Tímová smart meteostanica na platforme ESP32. Meria teplotu
  a vlhkosť na dvoch miestach (dnu/vonku) pomocou dvoch DHT22 senzorov, sťahuje
  predpoveď počasia z internetu cez API a všetko zobrazuje na farebnom TFT
  displeji. Ovláda sa otočným enkodérom a štyrmi tlačidlami.

Reálny prototyp:

![Prototyp meteostanice](../../img/zariadenie-vrch.jpg)

## 2️⃣ Členovia tímu

| ST ID | Meno / GitHub | Rola v tíme | Kompetencie |
|-------|---------------|-------------|-------------|
| ST_420 | Filip Zubaj ([zubajfilip](https://github.com/zubajfilip)) | Návrh a dokumentácia | diagramy (bloková schéma, dátový model), SDLC a 7Ds dokumentácia, KNIFE |
| ST_420 | Marek Vatrt ([MarekVatrt](https://github.com/MarekVatrt)) | Hardvér a firmware | zapojenie ESP32, senzorov a displeja, programovanie firmvéru – skúsenosti z bakalárskej práce |

**Tímový projekt:** PRJ 420

## 3️⃣ Motivácia tímu
- **Fyzická informatika:** chceme si vyskúšať, ako sa softvér stretáva s reálnym svetom –
  senzory, displej, tlačidlá, enkodér. Nie len kód na obrazovke, ale zariadenie, ktoré niečo
  meria a dá sa chytiť do ruky.
- **Zaujímavý a praktický predmet:** meteostanica je téma, ktorú každý pozná a používa každý
  deň, a zároveň v nej je všetko podstatné z IoT – senzory, Wi-Fi, API, používateľské rozhranie.
- **Doplnenie sa v tíme:** Marek má skúsenosti s hardvérom z bakalárskej práce, Filip sa
  sústreďuje na návrh systému, diagramy a dokumentáciu – každý sa učí od druhého.
- **Problém:** Nie vždy stačí pozrieť si počasie na mobile, aby sme vedeli, ako sa
  obliecť. Niekedy treba vizualizáciu, viac zdrojov, alebo jednoducho údaje priamo
  z miesta, kde sa nachádzame.
- Projekt je stavaný doslova „na doske“ – dá sa kedykoľvek rozšíriť o novú funkciu.
- Učíme sa na ňom v praxi pracovať s ESP32: čítanie senzorov, HTTP requesty na API,
  menu ovládané enkodérom.

## 4️⃣ Cieľ a pridaná hodnota projektu
- **Cieľ:** funkčná, lacná a plne upraviteľná meteostanica, ktorá ukáže teplotu
  z dvoch miest + online predpoveď a „na prvý pohľad“ povie, či je vonku kosa.
- **Úspech spoznáme podľa toho, že:**
  - oba DHT22 senzory vracajú reálne hodnoty,
  - po stlačení API tlačidla sa zobrazí predpoveď pre zvolené mesto,
  - celé menu sa dá ovládať enkodérom a tlačidlami.

## 5️⃣ Popis riešenia
- **Dvojité meranie:** jeden DHT22 dnu, druhý vonku z okna (môže byť aj inde – napr. v teráriu).
- **Otočný enkodér:** scrollovanie v nastaveniach, prepínanie funkcií.
- **API tlačidlo:** manuálne stiahnutie najnovšej predpovede pre zvolené mesto
  (OpenWeather). Zoznam 71 okresných miest SR, výber v nastaveniach.
- **Displej:** 2.8" 240×320 SPI TFT (ILI9341) na šírku, so screensaverom.

Bloková schéma: [Architecture Diagram](../../projects/sdlc/03-Design/architecture-diagram.md)

## 6️⃣ Projektový plán
- Odhadovaný čas na prácu: **3–5 hodín / týždeň** na člena tímu
- Predpokladaný stav v čase prezentácie: **funkčný prototyp**
- Hlavné míľniky:
  - [x] Príprava (výber HW, bloková schéma)
  - [ ] Implementácia (displej, enkodér a API hotové; DHT22 rozpracované)
  - [ ] Testovanie
  - [ ] Prezentácia

### 📅 Míľniky a výstupy
- **Do januára dodáme:**
  - [ ] prototyp
  - [ ] prezentáciu
  - [ ] dokumentáciu

## 7️⃣ Zákazník a hodnoty
- **Domácnosti a byty** – kompaktné stolové riešenie bez montáže.
- **Rodiny a seniori** – jednoduché ovládanie tlačidlami, bez mobilnej aplikácie.
- **Domáce pracovne** – prehľad mikroklímy priamo na stole.
- **Študenti a začiatočníci s IoT** – ukážka čítania senzorov, HTTP requestov a menu cez enkodér.
- **DIY nadšenci a makeri** – vlastný smart gadget do izby, neskôr napojiteľný napr. na Home Assistant.
- **My (a ktokoľvek, kto sa chce ráno rýchlo rozhodnúť, ako sa obliecť)** – rýchly vizuálny check počasia.

**Typické situácie:** ranný odchod z domu (prehľad počasia pri dverách), zdravá klíma v izbe
(vlhkosť počas vykurovania), plánovanie dňa (trojhodinová predpoveď zrážok), rýchla
orientácia bez hľadania mobilu.

**Čo používateľ získa:** stačí zapojiť do USB – žiadny účet, cloud ani aplikácia, žiadna
montáž na strechu, výber zo 71 okresných miest a zariadenie funguje samostatne bez registrácie.

Návrhové alternatívy, ktoré sme zamietli: [🧪 Návrhové iterácie](../../projects/sdlc/03-Design/design-iterations.md).

## 8️⃣ Očakávané výstupy
- **Dokumentácia:** tento repozitár (STHDF sekcie + SDLC), README, KNIFE článok.
- **Artefakty:** firmware v `firmware/`, fyzický prototyp, bloková schéma.

## 📚 Kontext
- Pôvodný tímový repozitár: [github.com/MarekVatrt/SMVIT](https://github.com/MarekVatrt/SMVIT)
- [OpenWeather API](https://openweathermap.org/forecast5), [Open-Meteo](https://open-meteo.com/)

## 🧭 Riziká a závislosti
- **Konflikty pinov / boot-strapping piny ESP32** (GPIO0, GPIO12) – DHT22 aktuálne
  nefungujú spolu s enkodérom na rovnakých GPIO.
- Závislosť na Wi-Fi a dostupnosti/limitoch API.

## 9️⃣ Reflexia a ďalšie kroky
Plány do budúcna (upgrady za pár drobných):
1. **LDR fotorezistor (~0.50 €)** – automatické stlmenie displeja v tme.
2. **PIR senzor pohybu (~1.50 €)** – svieti len keď je niekto pred stanicou.
3. **BMP280 (~2.00 €)** – tlak vzduchu → lokálna predpoveď dažďa aj bez Wi-Fi.
4. **Senzor rýchlosti vetra** – zvažujeme.

---

## Navigácia
- [↩️ Späť](../index.md)
