---
# 🧩 Versioning – systém dopĺňa automaticky
fm_version: "1.0.1"

# Dátum buildu – generuje skript
fm_build: "2026-11-16T14:48:20.413597+00:00"

# Poznámka k verzii – voliteľné
fm_version_comment: ""


# 🆔 IDENTITY --------------------------------------------------------

# ID generuje CLI / skript

# Unikátne UUID – generuje skript
guid: "6f61fe87-29de-4b60-9a51-d17ef48ca0e5"


# 🧭 CONTEXT ---------------------------------------------------------

# DAO / doména (knife, sdlc, q12, 7ds...) dopĺňa skript
dao: "sthdf"

# Názov zápisu – dopĺňa používateľ
title: "Non-Functional Requirements"

# Krátky popis – dopĺňa používateľ (voliteľné)
description: "Nefunkčné požiadavky meteostanice."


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

# 🔧 Non-Functional Requirements (NFR)

| ID | Oblasť | Požiadavka |
|----|--------|------------|
| NFR-01 | Cena | lacné, bežne dostupné komponenty (ESP32, DHT22, TFT, enkodér) |
| NFR-02 | Odozva UI | reakcia na tlačidlo / enkodér bez viditeľného oneskorenia (debounce 35 ms) |
| NFR-03 | Spoľahlivosť ovládania | 1 klik enkodéra = 1 krok v menu |
| NFR-04 | Sieť | timeout pripojenia na Wi-Fi a HTTP požiadavky 15 s, pri chybe zrozumiteľná hláška na displeji |
| NFR-05 | Pamäť | parsovanie JSON s filtrom, aby sa odpoveď API zmestila do RAM ESP32 |
| NFR-06 | Bezpečnosť | Wi-Fi heslo a API kľúč nie sú vo verejnom repozitári |
| NFR-07 | Rozšíriteľnosť | voľné GPIO a modulárny kód pre ďalšie senzory (LDR, PIR, BMP280) |
| NFR-08 | Otvorenosť | open-source kód a dokumentácia |

> ℹ️ HTTPS klient používa `setInsecure()` (bez overenia certifikátu) – pre školský
> prototyp postačuje, pre produkciu by sa mal overovať certifikát.

**Navigation:** [⬆️ Up](./index.md) · [🏠 Home](../index.md)
