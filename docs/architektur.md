# Architektur

Ergänzt die [README](../README.md), die den Ablauf und den Supervisor im Überblick zeigt. Hier stehen die Details zum Code.

## Datenfluss

Die Module tauschen Daten nur über die Variablen in `zustand.h` aus. Funktionen ruft ein Modul nur aus Dateien auf, die vorher eingebunden sind (z. B. `umschaltenAuf()` aus `kfz.h`).

```mermaid
flowchart LR
    T["Taster"] --> E["eingaben.h"]
    E -->|Merk-Variablen| SUP["supervisor.h"]
    BAHN["bahn.h<br>läuft immer"] --> SUP
    SUP --> AB["Abläufe<br>kfz, fussgaenger,<br>nacht_rtw, bahn"]
    AB --> SOLL[("Sollbild")]
    PF["pfeile.h, bus.h"] --> SOLL
    SOLL --> SI{"sicherheit.h"}
    SI --> AUS["ausgaben.h<br>anzeige.h<br>akustik.h"]
```

## Module

| Datei | Aufgabe | Meilenstein |
|---|---|---|
| `ArduinoMergan.ino` | bindet alle Module ein, `setup()` und `loop()` | – |
| `config.h` | alle Pins und Zeiten | – |
| `typen.h` | eigene Datentypen (`enum`) | – |
| `zustand.h` | gemeinsame Variablen, Sollbild, `zeitUm()` | – |
| `ausgaben.h` | Pins einrichten, Sollbild → LEDs | M1, M5, M8, M9 |
| `eingaben.h` | Taster lesen, Tastendruck merken | M2, M6–M8 |
| `kfz.h` | Kfz-Ampeln sicher umschalten, Grundzustand | M2, M7 |
| `fussgaenger.h` | Fußgängerzyklus als Phasentabelle | M2, M3 |
| `supervisor.h` | Modus nach Priorität wählen und ausführen | M2 → M9 |
| `anzeige.h` | LCD-Countdown | M3 |
| `akustik.h` | Blindenampel | M4 |
| `pfeile.h` | Abbiegepfeile nach Konfliktmatrix | M5 |
| `sicherheit.h` | Sicherheitsprüfung und Failsafe | M5, M8, M9 |
| `nacht_rtw.h` | Nachtschaltung und RTW | M6, M7 |
| `bus.h` | Busampel | M8 |
| `bahn.h` | Bahnübergang und Straßenbahnsignale | M9 |

**Warum `.h`-Dateien statt `.cpp`?** Alle Module werden in die eine `.ino` eingebunden, für den Compiler ist das ein einziges Programm. So können alle Module die Variablen aus `zustand.h` direkt benutzen, ohne `extern`. Dafür ist die Reihenfolge der `#include`-Zeilen wichtig: Ein Modul darf nur Funktionen aus Modulen aufrufen, die **vorher** eingebunden wurden.

## Drei Techniken, die überall vorkommen

**1. Warten ohne `delay()`** (E6). Jeder Ablauf merkt sich, wann sein Schritt begonnen hat, und prüft in jedem `loop()`, ob die Zeit um ist:

```cpp
if (zeitUm(schrittStart, ZEIT_GELB)) {   // 2 s vorbei?
  schritt++;                              // nächster Schritt
  schrittStart = millis();                // ab jetzt zählt die neue Zeit
}
```

**2. Tastendruck merken.** Ein Taster zählt nur im Moment des Drückens (Wechsel von HIGH auf LOW, wegen `INPUT_PULLUP`). Dann wird eine Merk-Variable gesetzt, z. B. `anforderungGemerkt = true`. Sie wird gelöscht, wenn der Fußgängerzyklus startet (und wieder gesetzt, falls Bahnübergang, RTW oder Nacht ihn unterbrechen, E11). So genügt ein kurzer Druck (A2.3), und während Nacht oder RTW geht nichts verloren (A6.1).

**3. Phasentabelle.** Der Fußgängerzyklus steht als Tabelle im Code (`struct Schritt` in `fussgaenger.h`), die Zeiten des Bahnübergangs als Liste in `config.h`. Jede Zeile ist ein Schritt mit Dauer und Signalbildern. Die Tabelle im Code sieht aus wie die in [zeitablauf.md](zeitablauf.md), eine Zeitänderung ist eine Zahl.

## Umschalten: eine Funktion für alle Wechsel

RTW, Bahnübergang und Grundzustand rufen `umschaltenAuf(nord, ost, sued, west)` auf (`kfz.h`). `true` heißt: Diese Richtung soll Grün bekommen. Die Funktion schaut, wie lange der Modus schon läuft (E19):

| Zeit seit Moduswechsel | soll Grün bekommen | soll Rot bekommen |
|---|---|---|
| 0–2 s | Rot (oder Gelb, wenn sie aus der Nacht kommt) | Gelb, falls sie Grün war oder aus der Nacht kommt |
| 2–3 s | Rot | Rot |
| 3–4 s | Rot-Gelb | Rot |
| ab 4 s | Grün | Rot |

Wartet ein Bus vor der roten Westampel, dauert Rot 2 s länger: Rot-Gelb von 5 bis 6 s, Grün ab 6 s (B1.4, E20).

Wer schon Grün hat und Grün behalten soll, bleibt einfach Grün.

## Failsafe

Erkennt `sollbildIstSicher()` einen Konflikt, setzt `failsafe()` alle Kfz- und Fußgängerampeln auf Rot, alle Pfeile aus und Bus und Straßenbahn auf „Halt“. Lieber steht die Kreuzung kurz still als dass zwei Konfliktströme Grün haben.

## Regeln für den Code

- kein `delay()`, keine Klassen, keine Zeiger, keine `String`-Objekte
- deutsche, sprechende Namen (`fussgaengerAblauf()`, nicht `fga()`)
- Funktionen höchstens etwa 30 Zeilen
- jede Datei beginnt mit einem Kommentarkopf: **Was**, **Warum**, Anforderungs-IDs, Meilenstein, **Erklärt von**
- wer eine Datei erklärt, trägt sich oben bei **Erklärt von** ein

## Gegenüber dem ersten Entwurf geändert

Grundlage war Lennarts Entwurf mit Supervisor, Event Queue und elf Managern. Geändert wurde:

| Erster Entwurf | Jetzt | Grund |
|---|---|---|
| Event Queue | eine Merk-Variable je Taster | Jede Anforderung zählt nur einmal, eine Warteschlange (Ringpuffer) bringt nichts. |
| 11 `.cpp`-Manager + `include/` | eine `.h` je Modul | kein `extern`, keine Klassen; in Velxio einfach als Dateien anlegbar |
| Conflict Manager **und** Safety Interlock | eine Funktion `sollbildIstSicher()` | beide hätten dasselbe geprüft |
| Kfz-Rot 4 s | 5 s | Tabelle 1 |
| Kfz-Ampel als fester Kreislauf | Grün bleibt, bis eine Anforderung kommt | A2.1 |
| `test/`-Ordner | [tests.md](tests.md) | Unit-Tests laufen nicht in Velxio |
