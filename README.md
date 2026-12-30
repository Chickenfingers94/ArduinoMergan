# ArduinoMergan – Ampelsteuerung einer Kreuzung

[![Kompilieren](https://github.com/Chickenfingers94/ArduinoMergan/actions/workflows/kompilieren.yml/badge.svg)](https://github.com/Chickenfingers94/ArduinoMergan/actions/workflows/kompilieren.yml)

Projektarbeit LF7 (ITS25-1): Ein **Arduino Mega 2560** steuert im Simulator **[Velxio](https://velxio.dev/docs/)** eine Kreuzung mit Verkehrs- und Fußgängerampeln, Abbiegepfeilen, Nachtschaltung, Rettungswagen-Vorrang, Busampel und Bahnübergang.

**Team:** Lennart Fricke · Ole *(Nachname: TODO)* · **Abgabe:** 31.12.2026, 20:00 Uhr (Frist in Moodle) als `2026-12-20_Projekt_Vorname-Nachname.vlx`

<p align="center">
  <img width="480" alt="Kreuzung" src="https://github.com/user-attachments/assets/47c20411-0775-4ba4-b1ce-bfa7fbc33960" />
</p>

## 1. Die Idee

Die Steuerung arbeitet **ohne `delay()`**. `loop()` läuft tausende Male pro Sekunde durch und prüft mit `millis()`, ob eine Phase vorbei ist. So reagiert die Ampel jederzeit auf Taster, und LCD, Buzzer und Bahnübergang laufen gleichzeitig weiter.

Jeder Durchlauf hat immer dieselben fünf Schritte:

```mermaid
flowchart LR
    E["1 Eingaben<br>Tastendruck merken"] --> S["2 Supervisor<br>Modus wählen"]
    S --> A["3 Ablauf<br>Sollbild füllen"]
    A --> P{"4 Sollbild<br>sicher?"}
    P -->|ja| O["5 Ausgabe<br>LEDs, LCD, Buzzer"]
    P -->|nein| F["Failsafe<br>alles Rot"]
    F --> O
```

Das **Sollbild** ist eine Sammlung von Variablen, die beschreibt, was jede Ampel gerade zeigen *soll*. Die Module schreiben nur hinein. LEDs schaltet allein Schritt 5, und auch erst, nachdem Schritt 4 das Sollbild auf Konflikte geprüft hat.

## 2. Der Supervisor

Der Supervisor entscheidet in jedem Durchlauf, welcher **Modus** gilt. Er fragt die Anforderungen der Reihe nach ab. Was weiter oben steht, hat Vorrang:

```mermaid
flowchart TD
    START(["Supervisor"]) --> B{"Bahnübergang zu?<br>(nachts nur mit RTW)"}
    B -->|ja| MB["Bahn-Räumung<br>Süd Grün, Südarm gesperrt"]
    B -->|nein| R{"RTW-Taster<br>gedrückt?"}
    R -->|ja| MR["RTW<br>nur RTW-Richtung Grün"]
    R -->|nein| N{"Nacht<br>aktiv?"}
    N -->|ja| MN["Nacht<br>Gelb blinkt"]
    N -->|nein| F{"Fußgänger<br>angefordert?"}
    F -->|ja| MF["Fußgängerzyklus"]
    F -->|nein| MG["Grundzustand<br>West-Ost Grün"]
```

Drei Regeln dazu:

- **Nichts geht verloren.** Ein Tastendruck wird gemerkt und abgearbeitet, sobald kein wichtigerer Modus mehr läuft. Wird ein Fußgängerzyklus oder RTW unterbrochen, startet er danach neu.
- **Der Bahnübergang läuft immer**, alle 60 s, auch bei Nacht und RTW. Der Supervisor fragt nur ab, ob er gerade schließt. Nachts blinkt die Kreuzung dabei weiter, außer ein RTW wartet.
- **Der Supervisor schaltet keine LEDs.** Er wählt nur den Modus, und der Ablauf des Modus füllt das Sollbild.

## 3. Der Code

Jeder Schritt steht in eigenen Dateien in [`src/ArduinoMergan/`](src/ArduinoMergan/):

| Schritt | Dateien | Aufgabe |
|---|---|---|
| Grundlagen | `config.h`, `typen.h`, `zustand.h` | Pins und Zeiten, Datentypen, gemeinsame Variablen und Sollbild |
| 1 Eingaben | `eingaben.h` | Taster lesen, Tastendruck merken |
| 2 Supervisor | `supervisor.h` | Modus nach Priorität wählen |
| 3 Ablauf | `kfz.h`, `fussgaenger.h`, `nacht_rtw.h`, `bahn.h`, `pfeile.h`, `bus.h` | je Modus das Sollbild füllen |
| 4 Prüfung | `sicherheit.h` | Konflikte erkennen, Failsafe |
| 5 Ausgabe | `ausgaben.h`, `anzeige.h`, `akustik.h` | LEDs, LCD, Buzzer |

`ArduinoMergan.ino` bindet alle Dateien ein und ruft sie in `loop()` in dieser Reihenfolge auf. Ausnahme: `bahnAblauf()` läuft schon vor dem Supervisor, weil dieser den Bahnschritt abfragt. Wer welche Datei erklärt, tragt ihr im Kopf der Datei ein (`Erklärt von: TODO`).

## 4. Stand und nächste Schritte

| | Meilenstein |
|---|---|
| ✅ | Planung und Grundgerüst (kompiliert) |
| 🟡 | **M1** Aufbau in Velxio, LEDs ansteuern |
| 🟡 | **M2** Grundzustand und Fußgängerzyklus |
| 🟡 | **M3** LCD-Countdown · **M4** Blindenampel |
| 🟡 | **M5** Abbiegepfeile und Sicherheitsprüfung (Konfliktmatrix noch ausfüllen) |
| 🟡 | **M6** Nacht · **M7** RTW |
| 🟡 | **M8** Busampel · **M9** Bahnübergang |

✅ fertig · 🟡 Code fertig, [Tests](docs/tests.md) durch das Team offen · ⬜ offen

## 5. Mitarbeiten

1. Docker Desktop starten, dann `docker start velxio`, <http://localhost:3080> öffnen und das Board **Arduino Mega 2560** wählen.
2. Mit **Open project** die Datei `velxio/ArduinoMergan.vlx` öffnen. Unter **Libraries** die Bibliothek **LiquidCrystal I2C** installieren. Das Velxio-Fenster sichtbar lassen, sonst läuft die Simulation viel zu langsam.
3. Einen Meilenstein umsetzen, in Velxio testen ([Tests](docs/tests.md)) und committen, z. B. `M2: Grundzustand (A2.1)`. GitHub prüft bei jedem Push automatisch, ob der Code kompiliert.
4. Am Ende jeder Sitzung das Projekt als `.vlx` exportieren und im Ordner `velxio/` ablegen.

Wir nutzen KI als Werkzeug. Was von ihr kommt und was wir selbst entschieden haben, steht im [KI-Protokoll](docs/ki-protokoll.md) und im [Entscheidungslog](docs/entscheidungen.md). Regeln für KI-Assistenten: [CLAUDE.md](CLAUDE.md).

## Mehr Details

| Dokument | Inhalt |
|---|---|
| [Anforderungen](docs/anforderungen.md) | Checkliste aller Anforderungen mit IDs |
| [Entscheidungen](docs/entscheidungen.md) | wie wir offene Punkte auslegen, offene Fragen an die Lehrkraft |
| [Aufgabenstellung](docs/aufgabenstellung.md) | Originaltext mit Abbildungen und Zeittabellen |
| [Architektur](docs/architektur.md) | Module, Techniken, Regeln für den Code |
| [Zustände](docs/zustaende.md) | Zustandsdiagramme: Ampel, Modi, Bahnübergang, Bus |
| [Zeitablauf](docs/zeitablauf.md) | Fußgängerzyklus (Variante A/B), Bahnübergang als Zeitstrahl |
| [Konfliktmatrix](docs/konfliktmatrix.md) | Wann welcher Abbiegepfeil leuchten darf |
| [Hardware](docs/hardware.md) | Bauteile und Pinbelegung |
| [Tests](docs/tests.md) | Testprotokoll je Meilenstein |
