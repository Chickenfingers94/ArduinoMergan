# Hardware: Bauteile und Pinbelegung

> **Status: Entwurf.** Die Pinbelegung ist ein Vorschlag. Bitte prüfen und Änderungen im [Entscheidungslog](entscheidungen.md) festhalten.

## Bauteilliste

| Baugruppe | Anzahl | Bauteil | Hinweis |
|---|---:|---|---|
| Steuerung | 1 | Arduino Mega 2560 | 54 digitale Pins, I²C an Pin 20/21 |
| Verkehrsampeln | 4 × 3 | LED rot, gelb, grün | je Zufahrt N, O, S, W eigene Pins (F2) |
| Abbiegepfeile | 4 × 2 | LED grün | je Zufahrt links + rechts |
| Fußgängerampeln | 8 × 2 | LED rot, grün | 2 Ampeln je Überweg; 2 Gruppen (N/S, W/O) |
| Blindenampel | 8 | Buzzer | einer je Fußgängerampel; 1 Pin je Gruppe |
| Anzeige | 1 | LCD 16x2 I²C | Velxio-Standardadresse `0x27` |
| Taster | 1 | Anforderung | Farbe **gelb** |
| Taster | 1 | Nacht | Farbe **schwarz** |
| Taster | 4 | RTW (N, O, S, W) | Farbe **rot** |
| Taster | 1 | Bus-Anmeldung | Farbe **blau** (B1) |
| Busampel | 3 | LED weiß | Halt, Halt zu erwarten, Fahrt frei (B1) |
| Andreaskreuze | 2 × 2 | LED gelb, rot | beide Kreuze parallel (B2) |
| Straßenbahnsignale | 2 × 3 | LED weiß | je Gleis/Richtung eigene Pins (B2) |
| Steckplatinen | n. B. | Breadboard | Anordnung wie Abbildung 1 |

**Summe:** 49 LEDs, 8 Buzzer, 7 Taster, 1 LCD.

## Pinbelegung (Vorschlag)

Gedanke dahinter: Jede Baugruppe bekommt einen **zusammenhängenden Pin-Block**. So bleibt die Verdrahtung in Velxio übersichtlich und die Pins lassen sich im Code leicht zuordnen. Pin 0/1 (Serieller Monitor) und 20/21 (I²C) bleiben frei. Taster liegen auf den Analog-Pins, die als digitale Eingänge nutzbar sind.

### Ausgänge

| Pin | Signal | Pin | Signal |
|---:|---|---:|---|
| 22 | Nord rot | 34 | Pfeil Nord links |
| 23 | Nord gelb | 35 | Pfeil Nord rechts |
| 24 | Nord grün | 36 | Pfeil Ost links |
| 25 | Ost rot | 37 | Pfeil Ost rechts |
| 26 | Ost gelb | 38 | Pfeil Süd links |
| 27 | Ost grün | 39 | Pfeil Süd rechts |
| 28 | Süd rot | 40 | Pfeil West links |
| 29 | Süd gelb | 41 | Pfeil West rechts |
| 30 | Süd grün | 42 | Fußgänger N/S rot |
| 31 | West rot | 43 | Fußgänger N/S grün |
| 32 | West gelb | 44 | Fußgänger W/O rot |
| 33 | West grün | 45 | Fußgänger W/O grün |
| 46 | Buzzer N/S | 48 | Bus „Halt“ |
| 47 | Buzzer W/O | 49 | Bus „Halt zu erwarten“ |
| 51 | Bahnübergang gelb | 50 | Bus „Fahrt frei“ |
| 52 | Bahnübergang rot | | |
| 2 | Straßenbahn West „Halt“ | 5 | Straßenbahn Ost „Halt“ |
| 3 | Straßenbahn West „Halt zu erwarten“ | 6 | Straßenbahn Ost „Halt zu erwarten“ |
| 4 | Straßenbahn West „Fahrt frei“ | 7 | Straßenbahn Ost „Fahrt frei“ |

### Eingänge und Bus

| Pin | Signal | Anschluss |
|---:|---|---|
| A0 | Anforderungstaster (gelb) | Taster gegen GND, `INPUT_PULLUP` |
| A1 | Nachttaster (schwarz) | Taster gegen GND, `INPUT_PULLUP` |
| A2 | RTW Nord (rot) | Taster gegen GND, `INPUT_PULLUP` |
| A3 | RTW Ost (rot) | Taster gegen GND, `INPUT_PULLUP` |
| A4 | RTW Süd (rot) | Taster gegen GND, `INPUT_PULLUP` |
| A5 | RTW West (rot) | Taster gegen GND, `INPUT_PULLUP` |
| A6 | Bus-Anmeldung (blau) | Taster gegen GND, `INPUT_PULLUP` |
| 20 | LCD SDA | I²C |
| 21 | LCD SCL | I²C |

**Warum `INPUT_PULLUP`?** Der interne Widerstand zieht den Pin auf HIGH. Gedrückt verbindet der Taster den Pin mit GND, der Pin liest LOW. So braucht kein Taster einen eigenen Widerstand, und die Verdrahtung bleibt einfach.

## In Velxio noch zu prüfen

- [ ] LED-Farbe **weiß** einstellbar? (Velxio: Farbe als Eigenschaft `color`, Liste nicht dokumentiert)
- [ ] Tasterfarben gelb, schwarz, rot, blau einstellbar? (Eigenschaft `color`, Standard rot)
- [ ] Buzzer: aktiv oder passiv? Funktioniert `tone()`? (`tone()` kann auf dem Mega nur einen Ton gleichzeitig erzeugen. Für zwei Gruppen ist ein kurzes `digitalWrite`-Klicken eventuell einfacher.)
- [ ] Bibliothek `LiquidCrystal_I2C` über **Libraries** in Velxio installierbar?
- [ ] Vorwiderstände an den LEDs nötig oder nur zur Optik? (Bei echter Hardware: ja, ca. 220 Ω)
- [ ] Mehrere LEDs/Buzzer parallel an einem Pin in Velxio möglich?
