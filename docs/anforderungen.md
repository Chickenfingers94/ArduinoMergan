# Anforderungen, Festlegungen und offene Fragen

Jede Anforderung hat eine ID. Die IDs stehen in den Code-Kommentaren und in den Commit-Nachrichten. Abgehakt wird erst, wenn die Anforderung in Velxio getestet ist.
Originaltext mit allen Abbildungen und Zeittabellen: [aufgabenstellung.md](aufgabenstellung.md).

## A1 – Kreuzung aufbauen

- [ ] **A1.1** Arduino Mega 2560 in Velxio, Kreuzung schematisch auf Breadboards wie Abbildung 1
- [ ] **A1.2** Linksabbiegestreifen in jeder Zufahrt
- [ ] **A1.3** Alle Signal-LEDs wie in Abbildung 1 angeordnet, Sondersignale wie Abbildung 2
- [ ] **A1.4** Leitungen nebeneinander verlegt (Kreuzungen erlaubt)

## A2 – Verkehrs- und Fußgängerampel mit Anforderungstaster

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

## A3 – Abbiegepfeile

- [ ] **A3.1** Je Zufahrt ein grüner Pfeil links und rechts neben der Verkehrsampel
- [ ] **A3.2** Pfeil erlaubt Abbiegen auch bei Rot der Zufahrt
- [ ] **A3.3** Pfeil nur, wenn konfliktfrei (kreuzende/einmündende Ströme und betroffene Fußgänger Rot)
- [ ] **A3.4** Pfeil erlischt mind. 3 s, bevor ein Konfliktstrom Grün bekommt
- [ ] **A3.5** Konfliktmatrix erstellt → [konfliktmatrix.md](konfliktmatrix.md)

## A4 – Nachtschaltung

- [ ] **A4.1** Schwarzer Taster schaltet den Nachtmodus ein und aus
- [ ] **A4.2** Nacht: nur Gelb blinkt an allen Verkehrsampeln, Fußgängerampeln aus
- [ ] **A4.3** Erst der Anforderungstaster schaltet die Ampeln wieder ein
- [ ] **A4.4** Nacht: Abbiegepfeile aus

## A5 – Rettungswagen (RTW)

- [ ] **A5.1** Ein roter RTW-Taster je Fahrtrichtung
- [ ] **A5.2** Nur die Ampel der RTW-Richtung Grün, alle anderen Verkehrs- und Fußgängerampeln Rot
- [ ] **A5.3** RTW hat höchste Priorität im Straßenverkehr (Anforderungen lösen währenddessen nichts aus)
- [ ] **A5.4** Während RTW alle Abbiegepfeile aus

## A6 – Prioritäten

- [ ] **A6.1** Anforderung während RTW/Nacht wird gemerkt und erst danach abgearbeitet
- [ ] **A6.2** Grüne Ampeln laufen bei RTW sofort über Gelb auf Rot (außer der RTW-Richtung)

## B1 – Busampel (Bonus)

- [ ] **B1.1** Busampel in der Westzufahrt mit 3 weißen LEDs (Halt, Halt zu erwarten, Fahrt frei)
- [ ] **B1.2** Blauer Bus-Anmeldetaster
- [ ] **B1.3** Ohne Anmeldung „Halt“
- [ ] **B1.4** Nach Anmeldung „Fahrt frei“, sobald West Grün zeigt; bei Rot 3 s Vorlauf vor dem übrigen Verkehr
- [ ] **B1.5** 5 s „Fahrt frei“ → 2 s „Halt zu erwarten“ → „Halt“
- [ ] **B1.6** Nacht: Busampel aus; RTW: „Halt“

## B2 – Straßenbahn und Bahnübergang (Bonus)

- [ ] **B2.1** Je Straßenrichtung ein Andreaskreuz mit Lichtzeichen (gelb, rot), je Gleis ein Straßenbahnsignal (3 weiße LEDs)
- [ ] **B2.2** Alle 60 s eine Straßenbahn, abwechselnd aus West und Ost, Ablauf nach Tabelle 3
- [ ] **B2.3** Straßenbahnsignal „Fahrt frei“ nur, solange die Lichtzeichen Rot zeigen
- [ ] **B2.4** Vor dem Schließen räumt die Kreuzung den Bereich zwischen Gleis und Kreuzung (Schritte 1–2)
- [ ] **B2.5** Schritte 2–7: alle Ströme in den Südarm Rot (geradeaus aus Nord, Pfeile Richtung Süd)
- [ ] **B2.6** Bahnübergang arbeitet immer, auch bei Nacht und RTW
- [ ] **B2.7** Bahnübergang hat Vorrang: RTW über den geschlossenen Übergang wartet; RTW unterbricht den Bahnablauf nie

## Unsere Festlegungen

Die Aufgabenstellung lässt Punkte offen. So legen wir sie aus (Alternativen: [entscheidungen.md](entscheidungen.md)).

| Nr. | Festlegung | Begründung |
|---|---|---|
| F1 | **Grundzustand:** West-Ost Grün, Nord-Süd Rot. Überwege N/S Grün, Überwege W/O Rot. | Abbildung 1 zeigt diesen Zustand; B2 Schritt 1 beginnt mit „Ost-West wechselt auf Rot“. |
| F2 | Nord- und Südampel bekommen **eigene Pins**. | RTW (A5.2) und Bahnübergang (B2) schalten nur eine Zufahrt Grün. |
| F3 | Fußgängerampeln in **zwei Gruppen**: N/S und W/O. | Passt zu den zwei LCD-Zeilen (A2.8) und den zwei Buzzer-Pins (A2.12). |
| F4 | **Priorität:** Bahnübergang > RTW > Nacht > Fußgänger. | B2.7, A5.3, A6.1. Anforderungen werden gemerkt. |
| F5 | **3 s bis zum Straßenseitenwechsel** = Wartezeit nach Tastendruck bis Gelb. | 3 s + 2 s Gelb + 1 s Sicherheitszone = `Gruen in 6s` (LCD-Beispiel). |
| F6 | **Zustandsautomat mit `millis()`**, kein `delay()`. | Taster, LCD, Buzzer und Bahnübergang müssen gleichzeitig weiterlaufen. |

## Offene Fragen an die Lehrkraft

- [ ] Wird bei einer Fußgängeranforderung nur West-Ost unterbrochen, oder wechselt die Kreuzung auf Nord-Süd? ([zeitablauf.md](zeitablauf.md))
- [ ] Stimmt unsere Auslegung der „3 Sekunden bis zum Straßenseitenwechsel“ (F5)?
- [ ] Wie endet die RTW-Schaltung: nach fester Zeit oder durch erneuten Tastendruck?
- [ ] Reicht ein Anforderungstaster für alle Überwege, oder ist je Gruppe (N/S, W/O) einer gemeint?
- [ ] Dürfen mehrere LEDs/Buzzer einer Gruppe parallel an einem Pin hängen?
