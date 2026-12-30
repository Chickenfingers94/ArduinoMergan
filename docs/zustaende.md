# Zustandsdiagramme

Die Diagramme sind die Vorlage für den Code: Jeder Zustand wird ein Wert in einem `enum`, jeder Pfeil eine `if`-Bedingung.

Die Steuerung besteht aus **drei Automaten**, die in jedem `loop()`-Durchlauf aktualisiert werden:

1. **Kreuzung** (Betriebsmodus: Grundzustand, Fußgängerzyklus, Nacht, RTW, Bahn-Räumung)
2. **Bahnübergang** (läuft immer, unabhängig vom Modus)
3. **Busampel** (hängt an der Westampel)

## 1. Eine einzelne Verkehrsampel

Jede Verkehrsampel hält immer diese Reihenfolge ein (Abbildung 3). Rot und Grün dauern so lange, wie der Modus es verlangt; Rot-Gelb und Gelb haben feste Zeiten. Jede Phasentabelle im Code muss diese Regel einhalten.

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

Welcher Modus gewinnt, entscheidet der Supervisor nach Priorität (README, Abschnitt 2). Dieses Diagramm zeigt, welche Wechsel es gibt.

```mermaid
stateDiagram-v2
    state "Grundzustand<br>W-O Grün, N-S Rot" as Grund
    state "Fußgängerzyklus" as Fuss
    state "Nacht<br>Gelb blinkt" as Nacht
    state "RTW<br>nur RTW-Richtung Grün" as RTW
    state "Bahn-Räumung<br>Südarm gesperrt" as Bahn

    [*] --> Grund
    Grund --> Fuss : Anforderung gemerkt
    Fuss --> Grund : Zyklus fertig oder Bus wartet

    Grund --> Nacht : Nachttaster
    Fuss --> Nacht : Nachttaster
    Nacht --> Grund : Anforderungs- oder Nachttaster

    Grund --> RTW : RTW-Taster
    Fuss --> RTW : RTW-Taster
    Nacht --> RTW : RTW-Taster
    Nacht --> Bahn : Bahn zu und (RTW wartet oder Nacht beendet)
    RTW --> Grund : Zeit um

    Grund --> Bahn : Bahn schließt
    Fuss --> Bahn : Bahn schließt
    RTW --> Bahn : Bahn schließt
    Bahn --> Grund : Bahn frei
    Bahn --> RTW : Bahn frei und RTW wartet
    Bahn --> Nacht : Nachttaster
```

| Situation | Verhalten | Quelle |
|---|---|---|
| Anforderung während RTW, Nacht oder Bahn | wird gemerkt, startet danach | A6.1 |
| Anforderung bei Nacht | Ampeln gehen an, danach startet der Zyklus | A4.3, A6.1, E16 |
| RTW-Taster, andere Richtung hat Grün | diese läuft sofort über Gelb auf Rot | A6.2 |
| Bahn schließt während Fußgängerzyklus oder RTW | wird unterbrochen, Anforderung bleibt gemerkt | E11, E13 |
| Bahn schließt bei Nacht | Kreuzung blinkt weiter, nur der Bahnübergang schaltet. Wartet ein RTW, wird geräumt. | E12, E13 |
| Zweiter RTW-Taster während einer RTW-Schaltung | wird gemerkt, kommt danach dran | E14 |
| Nach RTW mit aktivem Nachtmodus | zurück in die Nacht (der Supervisor prüft `nachtAktiv`) | E4 |

Jeder Wechsel von Grün auf Rot läuft über Gelb und die Sicherheitszone (Diagramm 1). Wer erst Rot-Gelb hat, geht bei einer Unterbrechung direkt zurück auf Rot. Alle Wechsel zu RTW, Bahn und Grundzustand macht dieselbe Funktion `umschaltenAuf()` (E19).

## 3. Bahnübergang (läuft immer)

Schritte nach Tabelle 3. Jeder Zustand ist ein Schritt mit fester Dauer. Danach wechselt die Richtung der nächsten Straßenbahn (West ↔ Ost).

```mermaid
stateDiagram-v2
    state "0: Frei (Schritt 8)<br>Lichtzeichen aus" as Frei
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
    Wartet --> Frei : West Grün (nicht im laufenden Zyklus) ODER 3 s vor West Grün
    Frei --> Erwarten : nach 5 s
    Erwarten --> Halt : nach 2 s

    Frei --> Erwarten : Bahn schließt

    Halt --> Aus : Nacht
    Wartet --> Aus : Nacht
    Frei --> Aus : Nacht
    Erwarten --> Aus : Nacht
    Aus --> Halt : Nacht beendet
```

Während RTW zeigt die Busampel „Halt“ (B1.6). Eine Busanmeldung bleibt bei Nacht und RTW gemerkt (E17).
