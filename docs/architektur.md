# Architektur

> Grundlage ist Lennarts Architekturentwurf (Supervisor, Module, Prioritäten, Sicherheitsprüfung, Failsafe).
> Für die Umsetzung auf dem Arduino wurde er vereinfacht; was sich geändert hat und warum, steht unten und in [entscheidungen.md](entscheidungen.md) (E9).

## Grundprinzip

Ein **Supervisor** sammelt alle Anforderungen und entscheidet nach Priorität, welcher Modus gilt. Er schaltet selbst keine LEDs.
Die Module schreiben nur in ein gemeinsames **Sollbild** (was jede Ampel zeigen soll). Erst nach der **Sicherheitsprüfung** wird das Sollbild auf die LEDs geschrieben.

```mermaid
flowchart TB
    T["Taster"] --> E["eingaben.h<br>Tastendrücke merken"]
    E --> SUP["supervisor.h<br>Modus nach Priorität"]
    BAHN["bahn.h<br>läuft immer"] --> SUP
    SUP --> KFZ["kfz.h / fussgaenger.h<br>Normalbetrieb"]
    SUP --> NR["nacht_rtw.h<br>Nacht, RTW"]
    SUP --> BR["bahn.h<br>Räumung"]
    KFZ --> SOLL[("Sollbild<br>zustand.h")]
    NR --> SOLL
    BR --> SOLL
    PF["pfeile.h"] --> SOLL
    BUS["bus.h"] --> SOLL
    SOLL --> SI{"sicherheit.h<br>Sollbild sicher?"}
    SI -->|ja| AUS["ausgaben.h<br>LEDs schalten"]
    SI -->|nein| FS["failsafe()<br>alles Rot"]
    FS --> AUS
    SOLL --> LCD["anzeige.h<br>LCD"]
    SOLL --> AK["akustik.h<br>Buzzer"]
```

## Prioritäten

| Priorität | Modus | Quelle |
|---:|---|---|
| 1 | Bahnübergang | B2.7 |
| 2 | RTW-Schaltung | A5.3 |
| 3 | Nachtmodus | A6.1 |
| 4 | Fußgängeranforderung | A2 |
| 5 | Grundzustand | A2.1 |

Anforderungen mit niedrigerer Priorität gehen nicht verloren, sie werden gemerkt (A6.1).

## Module

| Datei | Aufgabe | Meilenstein |
|---|---|---|
| `ArduinoMergan.ino` | `setup()` und `loop()`, bindet alle Module ein | – |
| `config.h` | alle Pins und Zeiten | – |
| `typen.h` | eigene Datentypen (`enum`) | – |
| `zustand.h` | gemeinsame Variablen, Sollbild, `zeitUm()` | – |
| `ausgaben.h` | Pins einrichten, Sollbild → LEDs | M1 |
| `eingaben.h` | Taster lesen, Tastendrücke merken | M2 |
| `kfz.h` | Kfz-Ampeln setzen, Grundzustand | M2 |
| `fussgaenger.h` | Fußgängerzyklus als Phasentabelle | M2, M3 |
| `supervisor.h` | Modus nach Priorität wählen und ausführen | M2, M6, M7, M9 |
| `anzeige.h` | LCD-Countdown | M3 |
| `akustik.h` | Blindenampel | M4 |
| `pfeile.h` | Abbiegepfeile nach Konfliktmatrix | M5 |
| `sicherheit.h` | Sicherheitsprüfung und Failsafe | M5 |
| `nacht_rtw.h` | Nachtschaltung und RTW | M6, M7 |
| `bus.h` | Busampel | M8 |
| `bahn.h` | Bahnübergang und Straßenbahnsignale | M9 |

**Warum `.h`-Dateien statt `.cpp`?** Alle Module werden in die eine `.ino` eingebunden. Für den Compiler ist das ein einziges Programm. So können alle Module die Variablen aus `zustand.h` direkt benutzen, ohne `extern`-Deklarationen. Die Reihenfolge der `#include`-Zeilen ist wichtig: Ein Modul darf nur Funktionen aus Modulen aufrufen, die **vorher** eingebunden wurden.

## Failsafe

Erkennt `sollbildIstSicher()` einen Konflikt, setzt `failsafe()`:

- alle Kfz-Ampeln und Fußgängerampeln auf Rot
- alle Abbiegepfeile aus
- Busampel und Straßenbahnsignale auf „Halt“

## Gegenüber dem ersten Entwurf geändert

| Erster Entwurf | Jetzt | Grund |
|---|---|---|
| Event Queue | eine Merk-Variable je Taster | Eine Warteschlange bräuchte einen Ringpuffer. Pro Taster reicht „gedrückt ja/nein“, weil jede Anforderung nur einmal zählt. |
| 11 `.cpp`-Manager + `include/` | eine `.h` je Modul, alles in einer `.ino` | kein `extern`, keine Klassen; in Velxio einfach als Dateien anlegbar |
| Conflict Manager **und** Safety Interlock | eine Funktion `sollbildIstSicher()` | beide hätten dasselbe geprüft |
| Kfz-Rot 4 s | Kfz-Rot 5 s | Tabelle 1 |
| Kfz-Ampel als fester Kreislauf | Grün bleibt, bis eine Anforderung kommt | A2.1: eine Richtung zeigt dauerhaft Grün |
| `test/`-Ordner | Testprotokoll `docs/tests.md` (folgt) | Unit-Tests laufen nicht in Velxio |
| englische Namen (`VehicleManager`) | deutsche Namen (`kfz.h`) | Entscheidung E10 |
