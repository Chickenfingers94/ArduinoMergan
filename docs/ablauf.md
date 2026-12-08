# Programmablauf und Code-Gliederung

> **Status: Entwurf.** Beschreibt, wie das Programm aufgebaut wird, bevor Code entsteht.

## Grundidee

Das Programm wartet nie mit `delay()`. Stattdessen läuft `loop()` tausende Male pro Sekunde durch und prüft jedes Mal mit `millis()`, ob die aktuelle Phase abgelaufen ist. Nur so können Taster, LCD-Countdown, Buzzer-Takt und Bahnübergang gleichzeitig arbeiten (Festlegung F6).

Beispiel für das Prinzip, das überall im Code vorkommt:

```cpp
// Ist die aktuelle Phase vorbei?
if (millis() - phasenStart >= phasenDauer) {
  naechstePhase();          // Zustand wechseln
  phasenStart = millis();   // neue Phase beginnt jetzt
}
```

## Ablauf von `loop()`

```mermaid
flowchart TD
    Start([loop beginnt]) --> E[1. Taster lesen<br>Tastendruck merken]
    E --> B[2. Bahnübergang aktualisieren<br>läuft immer]
    B --> M{3. Modus bestimmen<br>nach Priorität}
    M -->|Bahn schließt| MB[Bahn-Räumung]
    M -->|RTW gedrückt| MR[RTW]
    M -->|Nacht aktiv| MN[Nacht]
    M -->|Anforderung gemerkt| MF[Fußgängerzyklus]
    M -->|sonst| MG[Grundzustand]
    MB --> S[4. Phase weiterschalten<br>wenn Zeit abgelaufen]
    MR --> S
    MN --> S
    MF --> S
    MG --> S
    S --> P[5. Abbiegepfeile berechnen<br>aus Konfliktmatrix]
    P --> BU[6. Busampel aktualisieren]
    BU --> A[7. Alle LEDs schreiben]
    A --> L[8. LCD aktualisieren<br>max. 1x pro Sekunde]
    L --> Z[9. Buzzer takten]
    Z --> Ende([loop endet])
```

**Wichtig:** Schritte 1–3 entscheiden nur, *was* passieren soll. Erst Schritt 7 schaltet die LEDs. So gibt es genau eine Stelle im Code, an der Ausgänge gesetzt werden – das macht Fehler leichter auffindbar.

## Taster lesen (Schritt 1)

Ein Taster soll nur kurz gedrückt werden müssen (A2.3). Deshalb merkt sich das Programm den **Moment des Drückens** (Flanke von HIGH nach LOW) in einer Variablen, z. B. `anforderungGemerkt = true`. Die Variable wird erst gelöscht, wenn der Fußgängerzyklus wirklich startet. So geht keine Anforderung verloren, auch nicht während Nacht oder RTW (A6.1).

## Code-Gliederung

Velxio erlaubt mehrere Dateien pro Projekt. Wir trennen nur das, was reine Konstanten sind; die Logik bleibt in einer Datei, damit keine `extern`-Deklarationen nötig sind.

| Datei | Inhalt |
|---|---|
| `pins.h` | alle Pin-Nummern als `const int` (aus [hardware.md](hardware.md)) |
| `zeiten.h` | alle Zeiten als `const unsigned long` in ms (aus Tabellen 1–3) |
| `ArduinoMergan.ino` | Zustände, `setup()`, `loop()` und alle Funktionen |

Gliederung der `.ino`-Datei (jeder Block mit Kommentarkopf „was + warum“):

| Block | Inhalt | Erklärt von |
|---|---|---|
| 1 | Bibliotheken, Zustände (`enum`), globale Variablen | TODO |
| 2 | `setup()`: Pins initialisieren, LCD starten | TODO |
| 3 | `loop()`: ruft nur die Funktionen der Blöcke 4–11 auf | TODO |
| 4 | Eingaben: Taster lesen, Tastendrücke merken | TODO |
| 5 | Modus bestimmen (Prioritäten) | TODO |
| 6 | Fußgängerzyklus (Phasentabelle) | TODO |
| 7 | Nacht und RTW | TODO |
| 8 | Abbiegepfeile | TODO |
| 9 | Ausgaben: `setzeAmpel(...)` und LEDs schreiben | TODO |
| 10 | LCD-Countdown und Buzzer | TODO |
| 11 | Busampel (B1) und Bahnübergang (B2) | TODO |

### Phasentabelle statt verschachtelter `if`s

Der Fußgängerzyklus und der Bahnübergang werden als **Tabelle** im Code abgelegt: Jede Zeile ist ein Schritt mit Dauer und Ampelzuständen. Das Programm geht die Zeilen nacheinander durch. Vorteil: Die Tabelle im Code sieht genauso aus wie die Tabelle in [zeitablauf.md](zeitablauf.md), und eine Zeitänderung ist eine einzige Zahl.

```cpp
// Skizze, noch kein fertiger Code
struct Schritt {
  unsigned long dauer;   // ms
  byte westOst;          // ROT, ROTGELB, GRUEN, GELB
  byte nordSued;
  byte fussgaengerNS;    // ROT oder GRUEN
  byte fussgaengerWO;
};
```

## Regeln für den Code

- Kein `delay()`, keine Klassen, keine Zeiger, keine dynamischen Strings.
- Deutsche, sprechende Namen (`fussgaengerZyklusStarten()`, nicht `fzs()`).
- Funktionen höchstens etwa 30 Zeilen.
- Jede Funktion nennt im Kommentar die Anforderungs-IDs, die sie umsetzt (z. B. `// A2.9, A2.10`).
