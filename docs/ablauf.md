# Programmablauf und Code-Gliederung

> **Status: Grundgerüst steht** (`src/ArduinoMergan/`). Die Funktionen werden Meilenstein für Meilenstein gefüllt.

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
    BU --> SI{7. Sollbild sicher?}
    SI -->|nein| FS[Failsafe: alles Rot]
    SI -->|ja| A[8. Alle LEDs schreiben]
    FS --> A
    A --> L[9. LCD aktualisieren<br>nur bei Änderung]
    L --> Z[10. Buzzer takten]
    Z --> Ende([loop endet])
```

**Wichtig:** Schritte 1–3 entscheiden nur, *was* passieren soll. Erst Schritt 8 schaltet die LEDs, nachdem Schritt 7 das Sollbild geprüft hat. So gibt es genau eine Stelle im Code, an der Ausgänge gesetzt werden – das macht Fehler leichter auffindbar.

## Taster lesen (Schritt 1)

Ein Taster soll nur kurz gedrückt werden müssen (A2.3). Deshalb merkt sich das Programm den **Moment des Drückens** (Flanke von HIGH nach LOW) in einer Variablen, z. B. `anforderungGemerkt = true`. Die Variable wird erst gelöscht, wenn der Fußgängerzyklus wirklich startet. So geht keine Anforderung verloren, auch nicht während Nacht oder RTW (A6.1).

## Code-Gliederung

Jedes Modul ist eine eigene `.h`-Datei in [`src/ArduinoMergan/`](../src/ArduinoMergan/). Welche Datei was macht und warum `.h` statt `.cpp`: [architektur.md](architektur.md).

Jede Datei beginnt mit einem Kommentarkopf:

```cpp
// =============================================================
// datei.h – Kurzbeschreibung
// Meilenstein: Mx                        Erklärt von: <Name>
//
// Was:   ...
// Warum: ...
// Anforderungen: A2.3, ...
// =============================================================
```

Offene Stellen sind mit `// TODO Mx:` markiert. Die Liste aller offenen Stellen liefert die Suche nach `TODO M2` usw.

### Phasentabelle statt verschachtelter `if`s

Der Fußgängerzyklus und der Bahnübergang werden als **Tabelle** im Code abgelegt: Jede Zeile ist ein Schritt mit Dauer und Ampelzuständen. Das Programm geht die Zeilen nacheinander durch. Vorteil: Die Tabelle im Code sieht genauso aus wie die Tabelle in [zeitablauf.md](zeitablauf.md), und eine Zeitänderung ist eine einzige Zahl. Siehe `struct Schritt` in `fussgaenger.h`.

## Regeln für den Code

- Kein `delay()`, keine Klassen, keine Zeiger, keine dynamischen Strings.
- Deutsche, sprechende Namen (`fussgaengerZyklusStarten()`, nicht `fzs()`).
- Funktionen höchstens etwa 30 Zeilen.
- Jede Funktion nennt im Kommentar die Anforderungs-IDs, die sie umsetzt (z. B. `// A2.9, A2.10`).
