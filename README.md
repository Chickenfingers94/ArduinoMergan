# ArduinoMergan – Ampelsteuerung einer Kreuzung

[![Kompilieren](https://github.com/Chickenfingers94/ArduinoMergan/actions/workflows/kompilieren.yml/badge.svg)](https://github.com/Chickenfingers94/ArduinoMergan/actions/workflows/kompilieren.yml)

LF7, ITS25-1 · Lennart Fricke und Ole *(Nachname: TODO)* · Arduino Mega 2560 im Simulator [Velxio](https://velxio.dev/docs/)

<img width="420" alt="Kreuzung" src="https://github.com/user-attachments/assets/47c20411-0775-4ba4-b1ce-bfa7fbc33960" />

## So funktioniert es

`loop()` läuft immer wieder durch dieselben sieben Blöcke. Kein Block wartet mit `delay()`. Deshalb reagiert die Kreuzung jederzeit auf Taster.

```mermaid
flowchart TD
    B1["1 Taster merken"] --> B2["2 Bahnübergang<br>läuft immer, alle 60 s"]
    B2 --> B3{"3 Supervisor<br>Was ist am wichtigsten?"}
    B3 -->|"Vorrang 1: Bahn, erste 15 s"| BAHN["4a Bahn<br>nur Süd Grün"]
    B3 -->|"Vorrang 2: RTW"| RTW["4b RTW<br>nur RTW-Richtung Grün"]
    B3 -->|"Vorrang 3: Nacht"| NACHT["4c Nacht<br>Gelb blinkt"]
    B3 -->|"sonst: nach Fahrplan"| GRUEN["4d Fahren<br>eine Straße Grün"]
    B3 -->|"danach"| ABB["4e Abbiegen<br>nur Pfeile Grün"]
    BAHN & RTW & NACHT & GRUEN & ABB --> B5["5 Pfeile und Bus"]
    B5 --> B6{"6 Sicher?"}
    B6 -->|ja| B7["7 Ausgabe<br>LEDs, LCD, Buzzer"]
    B6 -->|nein| FS["Failsafe: alles Rot"] --> B7
    B7 -->|"nächster Durchlauf"| B1
```

- **Sollbild:** Die Blöcke 2 bis 5 schalten keine LED. Sie schreiben nur in Variablen, was die Ampeln zeigen *sollen*. Block 6 prüft das, erst Block 7 schaltet.
- **Tasten werden gemerkt:** Ein Tastendruck wartet, bis er an der Reihe ist. Fußgänger bekommen nur auf Knopfdruck Grün (E15).
- **Pfeile:** Ist das Grün einer Straße vorbei, dürfen ihre Linksabbieger los (E21).
- **Ausnahme zu Vorrang 1:** Nachts blinkt die Kreuzung weiter, wenn die Bahn kommt.
- **Fahrplan:** Jede Minute läuft gleich ab (E8). Vor jedem Grün wird 4 s umgeschaltet.

| Sekunde | Wer ist dran? |
|---|---|
| 0–15 | Bahn kommt, Süd räumt die Gleise |
| 19–29 | West und Ost |
| 32–37,5 | Linksabbieger aus West und Ost, Rechtsabbieger aus Nord und Süd |
| 41,5–51,5 | Nord und Süd |
| 54,5–60 | Linksabbieger aus Nord und Süd, Rechtsabbieger aus West und Ost |

## Welcher Block steht wo im Code?

Die Nummern stehen auch in `loop()` und oben in jeder Datei.

| Block | Datei | Wichtigste Funktion |
|---|---|---|
| 1 Taster merken | [`eingaben.h`](src/ArduinoMergan/eingaben.h) | `eingabenLesen()` |
| 2 Bahnübergang | [`bahn.h`](src/ArduinoMergan/bahn.h) | `bahnAblauf()` |
| 3 Supervisor | [`supervisor.h`](src/ArduinoMergan/supervisor.h) | `modusBestimmen()` |
| 4a Bahn | [`bahn.h`](src/ArduinoMergan/bahn.h) | `bahnRaeumungAblauf()` |
| 4b RTW, 4c Nacht | [`nacht_rtw.h`](src/ArduinoMergan/nacht_rtw.h) | `rtwAblauf()`, `nachtAblauf()` |
| 4d Fahren | [`fahrplan.h`](src/ArduinoMergan/fahrplan.h), [`kfz.h`](src/ArduinoMergan/kfz.h) | `phaseLautPlan()`, `umschaltenAuf()` |
| 4e Abbiegen | [`pfeile.h`](src/ArduinoMergan/pfeile.h) | `pfeilPhaseAblauf()` |
| 5 Pfeile und Bus | [`pfeile.h`](src/ArduinoMergan/pfeile.h), [`bus.h`](src/ArduinoMergan/bus.h) | `pfeileBerechnen()`, `busAblauf()` |
| 6 Sicher? | [`sicherheit.h`](src/ArduinoMergan/sicherheit.h) | `sollbildIstSicher()`, `failsafe()` |
| 7 Ausgabe | [`ausgaben.h`](src/ArduinoMergan/ausgaben.h), [`anzeige.h`](src/ArduinoMergan/anzeige.h), [`akustik.h`](src/ArduinoMergan/akustik.h) | `ausgabenSchreiben()`, `anzeigeAktualisieren()`, `akustikAblauf()` |

Alle Blöcke benutzen: [`config.h`](src/ArduinoMergan/config.h) (Pins und Zeiten), [`typen.h`](src/ArduinoMergan/typen.h) (Namen wie `NORD`), [`zustand.h`](src/ArduinoMergan/zustand.h) (gemeinsame Variablen, Sollbild).

## Ordner

```text
ArduinoMergan/
├── src/ArduinoMergan/     der Code, eine Datei je Block
├── velxio/                Schaltung + Code zum Öffnen in Velxio (= Abgabe)
├── demo/index.html        animierte Kreuzung zum Ausprobieren (Extra, von der KI)
└── docs/
    ├── anforderungen.md   Was muss die Kreuzung können? Wie testen wir es?
    ├── entscheidungen.md  Wie legen wir unklare Stellen aus?
    └── konfliktmatrix.md  Wann darf welcher Pfeil leuchten?
```

`A2.3` im Code ist eine Anforderung, `E5` eine Entscheidung. `CLAUDE.md` enthält Regeln für die KI, `.github/` kompiliert den Code bei jedem Push.

**Ohne Velxio ansehen:** `demo/index.html` im Browser öffnen und die Taster drücken. Die Ampellogik darin ist aus dem Arduino-Code übersetzt (Stand 31.12.2026).

## Starten

1. `docker start velxio`, dann <http://localhost:3080> öffnen.
2. **Open project** → `velxio/ArduinoMergan.vlx`, unter **Libraries** „LiquidCrystal I2C“ installieren.
3. **Run** drücken und das Fenster sichtbar lassen, sonst läuft die Zeit zu langsam.

Code geändert? Dann auch die `.vlx` neu exportieren. **Abgabe:** 31.12.2026, 20:00 Uhr, als `2026-12-20_Projekt_Vorname-Nachname.vlx`.
