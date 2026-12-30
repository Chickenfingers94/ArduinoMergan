# Konfliktmatrix für die Abbiegepfeile

> **Status: von uns auszufüllen.** Die KI hat nur die Struktur und ein Beispiel vorbereitet. Die Matrix ist Teil der geforderten Eigenleistung (A3.5).

## Verkehrsströme

Rechtsverkehr. „Ziel“ ist der Arm, in den der Strom einfährt.

| Kürzel | Zufahrt | Richtung | Ziel |
|---|---|---|---|
| N-G | Nord | geradeaus | Süd |
| N-R | Nord | rechts | West |
| N-L | Nord | links | Ost |
| O-G | Ost | geradeaus | West |
| O-R | Ost | rechts | Nord |
| O-L | Ost | links | Süd |
| S-G | Süd | geradeaus | Nord |
| S-R | Süd | rechts | Ost |
| S-L | Süd | links | West |
| W-G | West | geradeaus | Ost |
| W-R | West | rechts | Süd |
| W-L | West | links | Nord |
| F-N | Überweg Nord | – | – |
| F-O | Überweg Ost | – | – |
| F-S | Überweg Süd | – | – |
| F-W | Überweg West | – | – |

## Regel (A3.3)

Ein Pfeil darf nur leuchten, wenn **alle** Ströme Rot zeigen, die

1. den Abbiegeweg **kreuzen**,
2. in **denselben Fahrstreifen** einfahren (gleiches Ziel),
3. als Fußgänger den **überquerten Überweg** benutzen.

Und: Der Pfeil erlischt **mindestens 3 s**, bevor einer dieser Ströme Grün bekommt (A3.4).

## Beispiel: Pfeil Nord rechts (N-R, Nord → West)

- Kreuzt: keinen Fahrzeugstrom (Rechtsabbieger fährt eng um die Ecke).
- Gleiches Ziel (West): **O-G** und **S-L**.
- Überquerte Überwege: **F-N** (beim Losfahren) und **F-W** (beim Einbiegen).

→ N-R darf nur leuchten, wenn O-G, S-L, F-N und F-W Rot sind.

> Korrektur vom 29.12.: F-N fehlte im ersten Beispiel der KI. Bitte bei jedem Pfeil beide Überwege prüfen.

## Matrix

`X` = Konflikt, leer = kein Konflikt. Zeilen sind die 8 Pfeile.

| Pfeil | N-G | N-R | N-L | O-G | O-R | O-L | S-G | S-R | S-L | W-G | W-R | W-L | F-N | F-O | F-S | F-W |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| **N-R** | – | – | – | X | | | | | X | | | | X | | | X |
| **N-L** | – | – | – | | | | | | | | | | | | | |
| **O-R** | | | | – | – | – | | | | | | | | | | |
| **O-L** | | | | – | – | – | | | | | | | | | | |
| **S-R** | | | | | | | – | – | – | | | | | | | |
| **S-L** | | | | | | | – | – | – | | | | | | | |
| **W-R** | | | | | | | | | | – | – | – | | | | |
| **W-L** | | | | | | | | | | – | – | – | | | | |

## Auswertung (nach dem Ausfüllen)

Für jeden Zustand aus [zeitablauf.md](zeitablauf.md) eintragen, welche Pfeile leuchten dürfen:

| Phase | Erlaubte Pfeile | Begründung |
|---|---|---|
| Grundzustand | | |
| Fußgängerzyklus: W-O Rot, Fußgänger W/O Grün | | |
| Bahnübergang Schritte 2–7 | | Pfeile in Richtung Süd (W-R, O-L) immer aus (B2.5) |
| Nacht, RTW | keine | A4.4, A5.4 |
