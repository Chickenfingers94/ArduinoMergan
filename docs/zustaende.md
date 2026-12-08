# Zustandsdiagramme

> **Status: Entwurf zur gemeinsamen Prüfung.** Die Diagramme sind die Vorlage für den Code: Jeder Zustand wird ein Wert in einem `enum`, jeder Pfeil eine `if`-Bedingung.

Die Steuerung besteht aus **drei Automaten**, die in jedem `loop()`-Durchlauf nacheinander aktualisiert werden:

1. **Kreuzung** (Betriebsmodus: Grundzustand, Fußgängerzyklus, Nacht, RTW, Bahn-Räumung)
2. **Bahnübergang** (läuft immer, unabhängig vom Modus)
3. **Busampel** (hängt an der Westampel)

## 1. Eine einzelne Verkehrsampel

Jede Verkehrsampel durchläuft immer dieselbe Reihenfolge (Abbildung 3). Rot und Grün dauern so lange, wie der Modus es verlangt. Rot-Gelb und Gelb haben feste Zeiten.

```mermaid
stateDiagram-v2
    direction LR
    state "Rot" as Rot
    state "Rot-Gelb (1 s)" as RotGelb
    state "Grün" as Gruen
    state "Gelb (2 s)" as Gelb
    Rot --> RotGelb : Modus will Grün
    RotGelb --> Gruen : nach 1 s
    Gruen --> Gelb : Modus will Rot
    Gelb --> Rot : nach 2 s
```

## 2. Betriebsmodus der Kreuzung

```mermaid
stateDiagram-v2
    state "Grundzustand<br>W-O Grün, N-S Rot<br>Überwege N/S Grün" as Grund
    state "Fußgängerzyklus<br>(Ablauf in zeitablauf.md)" as Fuss
    state "Nacht<br>Gelb blinkt, Rest aus" as Nacht
    state "RTW<br>nur RTW-Richtung Grün" as RTW
    state "Bahn-Räumung<br>Süd Grün, Südarm gesperrt" as Bahn

    [*] --> Grund
    Grund --> Fuss : Anforderung gemerkt
    Fuss --> Grund : Zyklus beendet

    Grund --> Nacht : Nachttaster
    Fuss --> Nacht : Nachttaster
    Nacht --> Grund : Anforderungstaster

    Grund --> RTW : RTW-Taster
    Fuss --> RTW : RTW-Taster
    Nacht --> RTW : RTW-Taster
    RTW --> Grund : RTW beendet

    Grund --> Bahn : Bahnübergang startet (alle 60 s)
    Fuss --> Bahn : Bahnübergang startet
    Bahn --> Grund : Bahnübergang frei
```

**Prioritäten (F4):** Bahnübergang > RTW > Nacht > Fußgängeranforderung.

| Situation | Verhalten | Anforderung |
|---|---|---|
| Anforderung während RTW oder Nacht | wird gespeichert, startet erst danach | A6.1 |
| RTW-Taster, eine andere Richtung hat Grün | diese läuft sofort über Gelb auf Rot | A6.2 |
| RTW würde über den geschlossenen Bahnübergang führen | RTW wartet, bis der Bahnübergang frei ist | B2.7 |
| Bahnübergang startet während RTW | Bahnablauf läuft trotzdem; Kreuzung bleibt im RTW, solange der RTW nicht in den Südarm fährt | B2.6, B2.7 |

### Noch zu entscheiden

- [ ] Wie endet RTW? Vorschlag: nach fester Zeit (z. B. 10 s) – einfacher als erneuter Tastendruck.
- [ ] Wohin nach Nacht → Anforderung: direkt in den Grundzustand oder gleich in den Fußgängerzyklus?
- [ ] Was passiert mit einem laufenden Fußgängerzyklus, wenn der Bahnübergang startet? Vorschlag: Zyklus zu Ende laufen lassen, Bahn-Räumung wartet (Tabelle 3 nennt Schritt 1 als Umschaltung, nicht als Abbruch). **Achtung:** Der Bahnablauf darf sich nicht beliebig verschieben – prüfen!

## 3. Bahnübergang (läuft immer)

Schritte nach Tabelle 3. Jeder Zustand ist ein Schritt mit fester Dauer. Danach wechselt die Richtung der nächsten Straßenbahn (West ↔ Ost).

```mermaid
stateDiagram-v2
    state "8: Frei<br>Lichtzeichen aus" as Frei
    state "1: Kreuzung umschalten (4 s)" as S1
    state "2: Räumen (6 s)" as S2
    state "3: Lichtzeichen Gelb (3 s)" as S3
    state "4: Rot, Bahn Halt (2 s)" as S4
    state "5: Bahn Fahrt frei (8 s)" as S5
    state "6: Bahn Halt zu erwarten (2 s)" as S6
    state "7: Bahn Halt, Räumzeit (2 s)" as S7

    [*] --> Frei
    Frei --> S1 : 60 s seit letztem Start
    S1 --> S2
    S2 --> S3
    S3 --> S4
    S4 --> S5
    S5 --> S6
    S6 --> S7
    S7 --> Frei : Richtung wechseln
```

Schritte 1–7 dauern zusammen 27 s, „Frei“ also 33 s je 60-s-Takt.

## 4. Busampel (B1)

```mermaid
stateDiagram-v2
    state "Halt" as Halt
    state "Angemeldet<br>wartet auf West" as Wartet
    state "Fahrt frei (5 s)" as Frei
    state "Halt zu erwarten (2 s)" as Erwarten
    state "Aus" as Aus

    [*] --> Halt
    Halt --> Wartet : Bustaster
    Wartet --> Frei : West Grün ODER 3 s vor West Grün
    Frei --> Erwarten : nach 5 s
    Erwarten --> Halt : nach 2 s

    Halt --> Aus : Nacht
    Wartet --> Aus : Nacht
    Aus --> Halt : Nacht beendet
```

Während RTW wird die Busampel auf „Halt“ gezwungen (B1.6). Offen: Bleibt eine Busanmeldung bei Nacht/RTW gespeichert?
