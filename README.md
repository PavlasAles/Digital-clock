<div align="center">

# ⏰ Digital Clock

**Digitální hodiny s RTC modulem a Arduinem**
*Vlastní plošný spoj, vlastní zdroj, vlastní 3D tištěná krabička.*

![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![KiCad](https://img.shields.io/badge/KiCad-314CB0?style=for-the-badge&logo=kicad&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![3D Print](https://img.shields.io/badge/3D%20print-Bambu%20Lab-00AE42?style=for-the-badge)
![Status](https://img.shields.io/badge/stav-ve%20v%C3%BDvoji-orange?style=for-the-badge)

<!-- 📸 Sem vlož hlavní fotku hotových hodin: -->
<!-- <img src="screenshots/hodiny.jpg" alt="Digitální hodiny" width="700"> -->

</div>

---

## 📖 O projektu

Digitální hodiny postavené na **Arduinu** a **RTC modulu** (Real Time Clock), který drží přesný čas i po odpojení napájení. Celý projekt je navržený od základu: schéma a plošný spoj v **KiCadu**, samostatná deska se **síťovým zdrojem** a krabička určená pro **3D tisk**.

> Cíl: hodiny, které nejsou jen na prkénku, ale vypadají a fungují jako hotové zařízení.

## ✨ Vlastnosti

- 🕒 Přesný čas díky RTC modulu se záložní baterií
- 🔌 Vlastní deska zdroje s transformátorem pro napájení ze sítě
- 🧩 Vlastní plošný spoj navržený v KiCadu (cca 250 × 130,5 mm)
- 🖨️ 3D tištěná krabička s otevřeným víkem, krytá plexisklem
- 🔩 Šroubování víka pomocí vsazených závitových vložek M3

## 🧰 Použitý hardware

| Součást | Popis |
|---|---|
| Arduino | Řídicí jednotka hodin |
| RTC modul | Uchovává aktuální čas |
| Deska `hodiny` | Hlavní plošný spoj (displej, ovládání) |
| Deska `zdroj` | Síťový zdroj s transformátorem |
| Krabička | Tisk na Bambu Lab, víko z plexiskla |
| Šrouby, vložky | M3 + M3 heat-set inserty |

<!-- ✏️ Doplň konkrétní typy: model Arduina, RTC (DS3231 / DS1307…), displej atd. -->

## 📁 Struktura repozitáře

```text
Digital-clock/
├── 📂 screenshots/     # fotky a snímky postupu stavby
├── 📂 kicad/           # schémata a plošné spoje (hodiny, zdroj)
├── 📂 arduino/         # zdrojový kód (kod_hodiny.ino)
└── 📄 README.md
```

> Struktura se postupně rozrůstá společně s projektem.

## 🚀 Jak to rozběhat

### 1. Software

1. Nainstaluj [Arduino IDE](https://www.arduino.cc/en/software).
2. Přes *Správce knihoven* nainstaluj knihovnu pro svůj RTC modul (např. `RTClib`).
3. Otevři `arduino/kod_hodiny.ino`.
4. Vyber správnou desku a port, potom **Nahrát**.

### 2. Hardware

1. Otevři projekty v [KiCadu](https://www.kicad.org/) a nech si vyrobit desky (soubory `.kicad_pcb`).
2. Osaď součástky podle schématu.
3. Připoj RTC modul k Arduinu.
4. Desku zdroje zapojuj pouze s kryty a dodržuj bezpečnost, pracuje se síťovým napětím.

> ⚠️ **Pozor:** Zdroj je připojený na 230 V. Stavbu provádějte opatrně a s ohledem na bezpečnost.

## 🖨️ 3D tištěná krabička

- Tvar vany s otevřeným vrchem, víko z plexiskla přišroubované M3 šrouby
- V každém rohu je vsazená závitová vložka M3
- Otvor 7 mm pro průchodku síťového kabelu u desky zdroje
- Rezervy v rozměrech počítají s Arduinem, které vyčnívá pod deskou, a s transformátorem nahoře

<!-- 📦 Sem později přidej složku /3d-print se soubory STL / 3MF -->

## 🗺️ Plány do budoucna

- [x] Návrh schématu a plošných spojů
- [x] Základní kód pro Arduino
- [ ] Hotová 3D tištěná krabička
- [ ] Fotodokumentace stavby
- [ ] Uspořádání repozitáře do složek
- [ ] Podrobný návod k sestavení

## 🤝 Příspěvky

Nápady a vylepšení jsou vítané. Otevři *issue* nebo pošli *pull request*.

## 📜 Licence

Zatím bez licence. Pokud chceš projekt sdílet volně, přidej např. [MIT](https://choosealicense.com/licenses/mit/).

---

<details>
<summary>🇬🇧 English summary</summary>

**Digital clock built with an Arduino and an RTC module.** The project includes custom KiCad PCBs (clock board + mains power supply board), Arduino firmware, and a 3D-printed enclosure with a plexiglass lid screwed down with M3 heat-set inserts.

</details>

<div align="center">

Vytvořil **[PavlasAles](https://github.com/PavlasAles)** ❤️

</div>
