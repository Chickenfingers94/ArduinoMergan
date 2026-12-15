# ArduinoMergan – Ampelsteuerung einer Straßenkreuzung

Projektarbeit im Lernfeld 7 (Klasse ITS25-1, Berufliche Schule Elmshorn): Steuerung einer Straßenkreuzung mit Verkehrs- und Fußgängerampeln, Abbiegepfeilen, Nachtschaltung, Rettungswagen-Vorrang, Busampel und Bahnübergang.
Umgesetzt auf einem **Arduino Mega 2560** im Simulator **[Velxio](https://github.com/davidmonterocrespo24/velxio)**.

| | |
|---|---|
| **Team** | Lennart Fricke · *Partner/in: TODO* |
| **Abgabe** | **So, 20.12.2026, 20:00 Uhr** (Moodle, eine Abgabe pro Gruppe) |
| **Datei** | `2026-12-20_Projekt_Vorname-Nachname.vlx` (keine Umlaute/Sonderzeichen, Name nur eines Gruppenmitglieds) |
| **Umfang** | Pflichtaufgaben 1–6 **und** Bonusaufgaben B1 + B2 → die Dokumentation (Aufgabe 7) entfällt |
| **Stand** | Grundgerüst steht, als Nächstes M1 |

> Die Aufgabenstellung im Originalwortlaut mit allen Abbildungen steht in [docs/aufgabenstellung.md](docs/aufgabenstellung.md).

## Inhalt

1. [Überblick](#überblick)
2. [Anforderungen](#anforderungen)
3. [Zeitvorgaben](#zeitvorgaben)
4. [Unsere Festlegungen](#unsere-festlegungen)
5. [Offene Fragen an die Lehrkraft](#offene-fragen-an-die-lehrkraft)
6. [Projektstruktur](#projektstruktur)
7. [Velxio starten](#velxio-starten)
8. [Arbeitsweise und KI-Nutzung](#arbeitsweise-und-ki-nutzung)

## Überblick

<p align="center">
  <img width="560" alt="Abbildung 1: Verkehrskreuzung" src="https://github.com/user-attachments/assets/47c20411-0775-4ba4-b1ce-bfa7fbc33960" /><br>
  <em>Abbildung 1: Verkehrskreuzung (Vorgabe aus der Aufgabenstellung)</em>
</p>

Die Kreuzung hat vier Zufahrten (Nord, Ost, Süd, West). Jede Zufahrt hat eine Verkehrsampel, einen Linksabbiegestreifen und zwei grüne Abbiegepfeile (links, rechts). An jedem Arm liegt ein Fußgängerüberweg. Im Westen gibt es eine Busspur, im Süden kreuzt eine Straßenbahn.

| Baugruppe | Bauteile (geplant) |
|---|---|
| Verkehrsampeln | 4 × (rot, gelb, grün) |
| Abbiegepfeile | 4 Zufahrten × (links, rechts), grüne LEDs |
| Fußgängerampeln | 8 × (rot, grün), geschaltet in zwei Gruppen N/S und W/O |
| Blindenampel | 8 Buzzer an 2 Pins (N/S, W/O) |
| Anzeige | LCD 16x2 mit I²C |
| Taster | Anforderung (gelb), Nacht (schwarz), 4 × RTW (rot), Bus (blau) |
| B1 Busampel | 3 weiße LEDs (Halt, Halt zu erwarten, Fahrt frei) |
| B2 Bahnübergang | 2 Andreaskreuze (gelb, rot), 2 Straßenbahnsignale (je 3 weiße LEDs) |

Pinbelegung und Bauteilliste: [docs/hardware.md](docs/hardware.md).

## Anforderungen

Jede Anforderung hat eine ID. Die IDs nutzen wir im Code-Kommentar, im Testprotokoll und in Commit-Nachrichten. Abgehakt wird erst, wenn die Anforderung in Velxio getestet ist.

### A1 – Kreuzung aufbauen

- [ ] **A1.1** Arduino Mega 2560 in Velxio, Kreuzung schematisch auf Breadboards wie Abbildung 1
- [ ] **A1.2** Linksabbiegestreifen in jeder Zufahrt
- [ ] **A1.3** Alle Signal-LEDs wie in Abbildung 1 angeordnet, Sondersignale wie Abbildung 2
- [ ] **A1.4** Leitungen nebeneinander verlegt (Kreuzungen erlaubt)

### A2 – Verkehrs- und Fußgängerampel mit Anforderungstaster

- [ ] **A2.1** Grundzustand: eine Richtung zeigt dauerhaft Grün (Verkehr und parallele Fußgänger)
- [ ] **A2.2** Nach Anforderung durchläuft die Verkehrsampel die Phasen aus Abbildung 3 mit den Zeiten aus Tabelle 1
- [ ] **A2.3** Taster nur kurz drücken, kein Halten nötig (Anforderung wird gespeichert)
- [ ] **A2.4** Fußgängerampel ohne Anforderung Rot
- [ ] **A2.5** Fußgänger Grün, sobald die Verkehrsampel Rot zeigt (Zeiten aus Tabelle 2)
- [ ] **A2.6** 3 Sekunden bis zum Straßenseitenwechsel
- [ ] **A2.7** Anforderungstaster ist gelb
- [ ] **A2.8** LCD 16x2 (I²C): Zeile 1 = Überwege N/S, Zeile 2 = Überwege W/O
- [ ] **A2.9** Bei Rot nach Anforderung: Countdown bis Grün (`N/S: Gruen in 6s`)
- [ ] **A2.10** Bei Grün: Countdown bis Rot (`W/O: Rot in 4s`)
- [ ] **A2.11** Keine Zeitanzeige ohne Anforderung, im Nachtmodus und bei RTW
- [ ] **A2.12** Buzzer an jeder Fußgängerampel (N/S und W/O je ein gemeinsamer Pin)
- [ ] **A2.13** Fußgänger Rot: langsames Tacken (ca. 1 Ton/s)
- [ ] **A2.14** Fußgänger Grün: schnelles Tacken (ca. 4 Töne/s)
- [ ] **A2.15** Nachtmodus: alle Buzzer aus

### A3 – Abbiegepfeile

- [ ] **A3.1** Je Zufahrt ein grüner Pfeil links und rechts neben der Verkehrsampel
- [ ] **A3.2** Pfeil erlaubt Abbiegen auch bei Rot der Zufahrt
- [ ] **A3.3** Pfeil nur, wenn konfliktfrei (kreuzende/einmündende Ströme und betroffene Fußgänger Rot)
- [ ] **A3.4** Pfeil erlischt mind. 3 s, bevor ein Konfliktstrom Grün bekommt
- [ ] **A3.5** Konfliktmatrix erstellt → [docs/konfliktmatrix.md](docs/konfliktmatrix.md)

### A4 – Nachtschaltung

- [ ] **A4.1** Schwarzer Taster schaltet den Nachtmodus ein und aus
- [ ] **A4.2** Nacht: nur Gelb blinkt an allen Verkehrsampeln, Fußgängerampeln aus
- [ ] **A4.3** Erst der Anforderungstaster schaltet die Ampeln wieder ein
- [ ] **A4.4** Nacht: Abbiegepfeile aus

### A5 – Rettungswagen (RTW)

- [ ] **A5.1** Ein roter RTW-Taster je Fahrtrichtung
- [ ] **A5.2** Nur die Ampel der RTW-Richtung Grün, alle anderen Verkehrs- und Fußgängerampeln Rot
- [ ] **A5.3** RTW hat höchste Priorität im Straßenverkehr (Anforderungen lösen währenddessen nichts aus)
- [ ] **A5.4** Während RTW alle Abbiegepfeile aus

### A6 – Prioritäten

- [ ] **A6.1** Anforderung während RTW/Nacht wird gemerkt und erst danach abgearbeitet
- [ ] **A6.2** Grüne Ampeln laufen bei RTW sofort über Gelb auf Rot (außer der RTW-Richtung)

### B1 – Busampel (Bonus)

- [ ] **B1.1** Busampel in der Westzufahrt mit 3 weißen LEDs (Halt, Halt zu erwarten, Fahrt frei)
- [ ] **B1.2** Blauer Bus-Anmeldetaster
- [ ] **B1.3** Ohne Anmeldung „Halt“
- [ ] **B1.4** Nach Anmeldung „Fahrt frei“, sobald West Grün zeigt; bei Rot 3 s Vorlauf vor dem übrigen Verkehr
- [ ] **B1.5** 5 s „Fahrt frei“ → 2 s „Halt zu erwarten“ → „Halt“
- [ ] **B1.6** Nacht: Busampel aus; RTW: „Halt“

### B2 – Straßenbahn und Bahnübergang (Bonus)

- [ ] **B2.1** Je Straßenrichtung ein Andreaskreuz mit Lichtzeichen (gelb, rot), je Gleis ein Straßenbahnsignal (3 weiße LEDs)
- [ ] **B2.2** Alle 60 s eine Straßenbahn, abwechselnd aus West und Ost, Ablauf nach Tabelle 3
- [ ] **B2.3** Straßenbahnsignal „Fahrt frei“ nur, solange die Lichtzeichen Rot zeigen
- [ ] **B2.4** Vor dem Schließen räumt die Kreuzung den Bereich zwischen Gleis und Kreuzung (Schritte 1–2)
- [ ] **B2.5** Schritte 2–7: alle Ströme in den Südarm Rot (geradeaus aus Nord, Pfeile Richtung Süd)
- [ ] **B2.6** Bahnübergang arbeitet immer, auch bei Nacht und RTW
- [ ] **B2.7** Bahnübergang hat Vorrang: RTW über den geschlossenen Übergang wartet; RTW unterbricht den Bahnablauf nie

## Zeitvorgaben

<p align="center">
  <img width="400" alt="Abbildung 3: Ampelphasen" src="https://github.com/user-attachments/assets/e32bfa4c-d8d7-4630-bae9-6490cfeb854c" /><br>
  <em>Abbildung 3: Phasen der Verkehrsampel</em>
</p>

| Tabelle 1: Verkehrsampel | s | | Tabelle 2: Fußgängerampel | s |
|---|---:|---|---|---:|
| Sicherheitszone (alles Rot) | 1 | | Sicherheitszone (alles Rot) | 1 |
| Rot | 5 | | Grün | 5 |
| Rot-Gelb | 1 | | Rot | 7 |
| Grün | 5 | | | |
| Gelb | 2 | | | |

*Tabelle 3: Ablauf am Bahnübergang (alle 60 s)*

| Schritt | Zustand | s |
|---:|---|---:|
| 1 | Ost-West über Gelb + Sicherheitszone auf Rot, Südzufahrt über Rot-Gelb auf Grün | 4 |
| 2 | Räumen: Süd Grün, alle Ströme in den Südarm Rot | 6 |
| 3 | Lichtzeichen Gelb | 3 |
| 4 | Lichtzeichen Rot, Straßenbahn „Halt“ (Sicherheitszeit) | 2 |
| 5 | Straßenbahn „Fahrt frei“ | 8 |
| 6 | Straßenbahn „Halt zu erwarten“ | 2 |
| 7 | Straßenbahn „Halt“ (Räumzeit) | 2 |
| 8 | Lichtzeichen aus, Kreuzung zurück in den Grundzustand | Rest |

Wie wir diese Zeiten zu einem Ablauf zusammensetzen: [docs/zeitablauf.md](docs/zeitablauf.md).

## Unsere Festlegungen

Die Aufgabenstellung lässt Punkte offen. Hier steht, wie wir sie auslegen und warum. Begründung und Alternativen: [docs/entscheidungen.md](docs/entscheidungen.md).

| Nr. | Festlegung | Begründung |
|---|---|---|
| F1 | **Grundzustand:** West-Ost-Verkehr Grün, Nord-Süd Rot. Überwege N/S Grün, Überwege W/O Rot. | Abbildung 1 zeigt genau diesen Zustand; B2 Schritt 1 startet ebenfalls mit „Ost-West wechselt auf Rot“. |
| F2 | Nord- und Südampel bekommen **eigene Pins** (nicht parallel geschaltet). | RTW schaltet nur die eigene Fahrtrichtung Grün (A5.2), B2 schaltet nur die Südzufahrt Grün. |
| F3 | Fußgängerampeln werden in **zwei Gruppen** geschaltet: N/S und W/O. | Passt zu den zwei LCD-Zeilen (A2.8) und den zwei Buzzer-Pins (A2.12). |
| F4 | **Priorität:** Bahnübergang > RTW > Nacht > Fußgängeranforderung. | B2.7, A5.3, A6.1. Anforderungen gehen nie verloren, sie werden gespeichert. |
| F5 | Die **3 s bis zum Straßenseitenwechsel** sind die Wartezeit zwischen Tastendruck und Beginn der Gelbphase. | Dann passt das LCD-Beispiel: 3 s warten + 2 s Gelb + 1 s Sicherheitszone = `Gruen in 6s`. |
| F6 | Programm als **Zustandsautomat mit `millis()`**, kein `delay()`. | Während einer Phase müssen Taster, LCD-Countdown, Buzzer-Takt und Bahnübergang weiterlaufen. |

## Offene Fragen an die Lehrkraft

- [ ] Wird bei einer Fußgängeranforderung nur West-Ost unterbrochen, oder wechselt die Kreuzung komplett auf Nord-Süd-Grün? (Tabelle 1 passt besser zur ersten Variante, siehe [docs/zeitablauf.md](docs/zeitablauf.md).)
- [ ] Stimmt unsere Auslegung der „3 Sekunden bis zum Straßenseitenwechsel“ (F5)?
- [ ] Wie endet die RTW-Schaltung: nach fester Zeit oder durch erneuten Tastendruck?
- [ ] Reicht ein Anforderungstaster für alle Überwege, oder ist je Gruppe (N/S, W/O) einer gemeint?
- [ ] Dürfen mehrere LEDs/Buzzer einer Gruppe parallel an einem Pin hängen (Fußgängerampeln, Andreaskreuze)?

## Projektstruktur

```text
ArduinoMergan/
├── README.md                  Projektübersicht (diese Datei)
├── src/ArduinoMergan/         Quelltext für Velxio
│   ├── ArduinoMergan.ino      setup() und loop(), bindet alle Module ein
│   ├── config.h               alle Pins und Zeiten
│   ├── typen.h                eigene Datentypen
│   ├── zustand.h              gemeinsame Variablen und Sollbild
│   ├── eingaben.h             Taster
│   ├── supervisor.h           Modus nach Priorität
│   ├── kfz.h, fussgaenger.h   Normalbetrieb
│   ├── nacht_rtw.h            Nacht und RTW
│   ├── pfeile.h               Abbiegepfeile
│   ├── bus.h, bahn.h          Bonus B1 und B2
│   ├── sicherheit.h           Sicherheitsprüfung und Failsafe
│   ├── ausgaben.h             Sollbild -> LEDs
│   └── anzeige.h, akustik.h   LCD und Buzzer
└── docs/
    ├── aufgabenstellung.md    Originaltext der Aufgabe mit Abbildungen
    ├── architektur.md         Module, Datenfluss, Prioritäten
    ├── hardware.md            Bauteile und Pinbelegung
    ├── zustaende.md           Zustandsdiagramme
    ├── ablauf.md              Ablauf von loop()
    ├── zeitablauf.md          Phasen und Zeiten als Zeitstrahl
    ├── konfliktmatrix.md      Konfliktmatrix für die Abbiegepfeile
    ├── entscheidungen.md      Entscheidungslog
    └── ki-protokoll.md        Protokoll der KI-Nutzung
```

Das Gerüst kompiliert bereits (Arduino Mega 2560), tut aber noch nichts: Alle offenen Stellen sind mit `// TODO M1` bis `// TODO M9` markiert. Aufbau und Begründung: [docs/architektur.md](docs/architektur.md).

## Velxio starten

Velxio läuft lokal als Docker-Container (Anleitung im Moodle-Kurs: „Installation des Schaltplansimulators Velxio“).

```powershell
docker start velxio
```

Danach im Browser <http://localhost:3080> öffnen, Board **Arduino Mega 2560** wählen. Nach dem Arbeiten:

```powershell
docker stop velxio
```

**Code nach Velxio übertragen:** In Velxio für jede Datei aus `src/ArduinoMergan/` eine Datei mit gleichem Namen anlegen und den Inhalt einfügen. Die Bibliothek **LiquidCrystal I2C** über **Libraries** installieren.

Projekt am Ende jeder Sitzung als `.vlx` exportieren und hier im Repo ablegen. Dokumentation: <https://velxio.dev/docs/>.

## Arbeitsweise und KI-Nutzung

Wir nutzen KI (Claude) als Werkzeug. Jede Zeile muss von uns erklärt werden können. Damit der eigene Anteil sichtbar ist, halten wir uns an diese Regeln:

1. **Erst planen, dann programmieren.** Zustände, Zeitablauf und Konfliktmatrix entstehen vor dem Code ([docs/](docs/)).
2. **Wir entscheiden.** Die KI schlägt Optionen vor, wir wählen aus und begründen die Wahl im [Entscheidungslog](docs/entscheidungen.md).
3. **Konfliktmatrix selbst erarbeiten.** Wir füllen sie aus, die KI prüft nur.
4. **Kleine Schritte.** Code entsteht in Meilensteinen (M1–M9), jeder wird in Velxio getestet und einzeln committet.
5. **Einfacher Code.** Keine Klassen, keine Zeiger, deutsche Namen, Funktionen von höchstens etwa 30 Zeilen, ein Kommentar je Block („was“ und „warum“).
6. **Transparenz.** Was die KI beigetragen hat und was wir geändert oder verworfen haben, steht im [KI-Protokoll](docs/ki-protokoll.md).
7. **Beide erklären.** Jeder Code-Block wird von einer Person in eigenen Worten erklärt (`docs/code-erklaerung.md`, folgt).

### Meilensteine

| M | Inhalt | Anforderungen |
|---|---|---|
| M1 | Aufbau in Velxio, alle LEDs testweise an | A1 |
| M2 | Grundzustand + Fußgängerzyklus | A2.1–A2.7 |
| M3 | LCD-Countdown | A2.8–A2.11 |
| M4 | Blindenampel (Buzzer) | A2.12–A2.15 |
| M5 | Abbiegepfeile | A3 |
| M6 | Nachtschaltung | A4 |
| M7 | RTW + Prioritäten | A5, A6 |
| M8 | Busampel | B1 |
| M9 | Bahnübergang | B2 |
