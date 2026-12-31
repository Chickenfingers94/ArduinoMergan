# Konfliktmatrix für die Abbiegepfeile

> Entwurf der KI vom 30.12.2026, vom Team noch zu prüfen (A3.5).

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
2. in **denselben Fahrstreifen** einfahren (gleiches Ziel; Ost hat zwei, aber wir zählen es trotzdem, denn man kann beide nehmen),
3. als Fußgänger den **überquerten Überweg** benutzen.

Und: Der Pfeil erlischt **mindestens 3 s**, bevor einer dieser Ströme Grün bekommt (A3.4).

## Beispiel: Pfeil Nord rechts (N-R, Nord → West)

- Kreuzt: keinen Fahrzeugstrom (Rechtsabbieger fährt eng um die Ecke).
- Gleiches Ziel (West): **O-G** und **S-L**.
- Überquerte Überwege: **F-N** (beim Losfahren) und **F-W** (beim Einbiegen).

→ N-R darf nur leuchten, wenn O-G, S-L, F-N und F-W Rot sind.

## Matrix

`X` = Konflikt, leer = kein Konflikt. Zeilen sind die 8 Pfeile.

| Pfeil | N-G | N-R | N-L | O-G | O-R | O-L | S-G | S-R | S-L | W-G | W-R | W-L | F-N | F-O | F-S | F-W |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| **N-R** | – | – | – | X |  |  |  |  | X |  |  |  | X |  |  | X |
| **N-L** | – | – | – | X |  | X | X | X |  | X |  | X | X | X |  |  |
| **O-R** |  |  |  | – | – | – | X |  |  |  |  | X | X | X |  |  |
| **O-L** | X |  | X | – | – | – | X |  | X | X | X |  |  | X | X |  |
| **S-R** |  |  | X |  |  |  | – | – | – | X |  |  |  | X | X |  |
| **S-L** | X | X |  | X |  | X | – | – | – | X |  | X |  |  | X | X |
| **W-R** | X |  |  |  |  | X |  |  |  | – | – | – |  |  | X | X |
| **W-L** | X |  | X | X | X |  | X |  | X | – | – | – | X |  |  | X |

Die Busspur zählt wie W-G, denn der Bus fährt auch geradeaus nach Ost. Ausnahme: W-R kreuzt die Busspur.

## Auswertung

Jeder Pfeil führt über den Überweg Nord oder Süd (Spalten F-N und F-S). Solange die Grün haben, darf also kein Pfeil leuchten. Deshalb leuchten sie erst, wenn das Grün der Straße vorbei ist (E21).

| Phase | Erlaubte Pfeile | Begründung |
|---|---|---|
| West und Ost fahren | keine | F-N und F-S können Grün sein, und jeder Pfeil stört noch jemanden von beiden |
| Nord und Süd fahren | keine | N-L und S-L stört der Gegenverkehr. N-R und S-R fahren in denselben Arm wie der Linksabbieger gegenüber. O-R und W-R haben dasselbe Ziel wie S-G und N-G. O-L kreuzt S-G und will in denselben Arm wie N-G, bei W-L ist es umgekehrt. |
| nach Nord-Süd | **N-L, S-L, O-R, W-R** | alle Autos und Fußgänger haben Rot, und die vier stören sich nicht: In der Matrix ist jedes Feld zwischen ihnen leer |
| nach West-Ost | **O-L, W-L, N-R, S-R** | genauso |
| Bahn kommt, Süd hat Grün | **S-R, S-L** | alle anderen Ströme und alle Fußgänger sind Rot. N-R, N-L, O-R, W-L stören Süd; O-L und W-R führen über die Gleise (B2.5) |
| Nacht, RTW | keine | A4.4, A5.4 |

A3.4: Gehen die Pfeile aus, dauert es genau 3 s, bis Fußgänger oder Bus Grün bekommen dürfen, und 4 s bis zu den Autos. Das gilt auch nach dem Räumen für die Bahn.
