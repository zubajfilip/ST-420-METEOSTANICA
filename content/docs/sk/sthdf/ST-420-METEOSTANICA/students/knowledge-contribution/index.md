---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.300776+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "a42aee9a-5e59-4fd3-a61d-b6ac15104e89"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "KNIFE – Rotary encoder na ESP32"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Spoľahlivé čítanie rotary enkodéra na ESP32 pomocou prerušení a debounce."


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
tags: ["knife", "esp32", "tutorial", "beginner"]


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


# 📚 Knowledge Contribution – Spoľahlivý rotary encoder na ESP32 (prerušenia + debounce)

> 💡 Téma vychádza z reálneho problému, ktorý sme riešili vo firmvéri našej
> [ESP32 Smart Meteostanice](../project-summary/index.md).

## 🔖 Názov a stručný popis
- **Téma:** Ako čítať lacný rotary encoder (KY-040) na ESP32 tak, aby jeden „klik“
  = jeden krok v menu.
- **Prečo je dôležitá:** Naivné čítanie v `loop()` preskakuje kroky alebo počíta
  dvojmo – menu je potom nepoužiteľné. Toto je častý problém začiatočníkov.

## 🎯 Čo rieši (účel, cieľ)
- Zákmity mechanických kontaktov (bounce) a stratené kroky pri rýchlom otáčaní.

## 🧩 Ako to rieši (princíp)
- Čítanie pinov **CLK/DT v prerušení** (`attachInterrupt(..., CHANGE)`, funkcia v `IRAM_ATTR`).
- Časový filter v ISR (ignorovať zmeny < 2.5 ms).
- Počítanie kroku len na **zostupnej hrane CLK**; smer podľa úrovne DT.
- Zdieľaný čítač chránený `portENTER_CRITICAL_ISR` / `portMUX_TYPE`.

## 🧪 Ako to použiť (aplikácia)
```cpp
portMUX_TYPE encMux = portMUX_INITIALIZER_UNLOCKED;
volatile int encStepQueue = 0;
volatile uint32_t lastEncIsrUs = 0;
volatile uint8_t lastStableClk = HIGH;

void IRAM_ATTR encoderISR() {
  uint32_t now = micros();
  if (now - lastEncIsrUs < 2500) return;          // debounce
  uint8_t clk = digitalRead(ENCODER_CLK_PIN);
  uint8_t dt  = digitalRead(ENCODER_DT_PIN);
  if (clk != lastStableClk) {
    lastStableClk = clk;
    lastEncIsrUs = now;
    if (clk == LOW) {                              // 1 krok na detent
      portENTER_CRITICAL_ISR(&encMux);
      encStepQueue += (dt == HIGH) ? 1 : -1;
      portEXIT_CRITICAL_ISR(&encMux);
    }
  }
}
```
Celá implementácia: `firmware/temp_kodik/temp_kodik.ino`.

---

## ⚡ Rýchly návod (Top)
1. CLK/DT na GPIO s `INPUT_PULLUP`, + na 3.3V.
2. `attachInterrupt` na CLK (a DT) s `CHANGE`.
3. V ISR len aktualizuj čítač, v `loop()` ho atomicky prečítaj a vynuluj.

## 📜 Detailný článok
### Problém
Enkodér KY-040 má dva výstupy (CLK a DT), ktoré sa pri otáčaní menia s fázovým posunom
(kvadratúrny signál). Z poradia zmien sa dá určiť smer. Mechanické kontakty však pri
každej zmene niekoľkokrát „zakmitajú“ – mikrokontrolér tak vidí viac hrán, než koľko
bolo reálnych krokov. Pri čítaní v `loop()` sa navyše kroky strácajú, keď program práve
prekresľuje displej alebo čaká na odpoveď API.

### Prístup 1 – tabuľkové (Gray-code) dekódovanie
Variant v `firmware/gray_code_variant/gray_code_variant.ino`:

- prerušenie na **oboch** pinoch (CLK aj DT) pri každej zmene,
- z predchádzajúceho a aktuálneho stavu (2 + 2 bity) sa vytvorí index do tabuľky
  `ENC_STATES[16]`, ktorá vráti `+1`, `-1` alebo `0` (neplatný prechod),
- hodnoty sa sčítavajú do akumulátora; jeden mechanický „klik“ KY-040 vyprodukuje
  **4 prechody**, preto sa krok započíta až pri ±4.

**Výhody:** neplatné prechody (zákmity) sa samé vynulujú, metóda je presná aj pri
rýchlom otáčaní.
**Nevýhody:** počet prechodov na klik sa líši podľa typu enkodéra (2 alebo 4) – pri
nesprávnom deliteli jeden klik posunie menu o dve položky alebo vôbec. Kód je ťažšie
pochopiteľný pre začiatočníka.

### Prístup 2 – hrana CLK + časový filter (aktuálna verzia)
Verzia v `firmware/temp_kodik/temp_kodik.ino` (ukážka vyššie):

- zmena CLK staršia ako 2.5 ms od poslednej sa ignoruje (debounce),
- krok sa počíta iba na **zostupnej hrane CLK**, smer určí úroveň DT,
- výsledok: **jeden klik = jeden krok** bez ohľadu na to, koľko prechodov enkodér generuje.

### Prečo sme zvolili prístup 2
| Kritérium | Gray-code tabuľka | Hrana CLK + filter |
|-----------|-------------------|--------------------|
| Robustnosť voči zákmitom | vysoká (tabuľka) | dobrá (časový filter) |
| 1 klik = 1 krok | závisí od delenia (2/4) | áno |
| Zrozumiteľnosť kódu | nižšia | vysoká |
| Vhodné pre | rýchle otáčanie, presné polohovanie | navigáciu v menu |

V meteostanici sa enkodér používa len na pohyb v menu – rýchlosť nie je kritická, ale
každý preskočený riadok používateľa hneď otrávi. Jednoduchšia verzia preto lepšie
zodpovedá tomu, na čo enkodér reálne potrebujeme.

## 💡 Tipy a poznámky
- Vyhni sa boot-strapping pinom ESP32 (GPIO0, GPIO2, GPIO12, GPIO15).
- Ak jeden klik preskočí dve položky, zmeň delenie krokov (4 → 2).

## ✅ Hodnota / Zhrnutie
- Spoľahlivé ovládanie menu za pár riadkov kódu, bez extra knižnice.

## 🗂️ Taxonómia KNIFE
- **Kategória:** IT / IoT
- **Typ:** návod
- **Tagy:** esp32, rotary-encoder, interrupts, debounce, arduino

## 🌍 Referencie
- [ESP32 Arduino – GPIO & interrupts](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/gpio.html)

## Navigácia
- [↩️ Späť](../index.md)
