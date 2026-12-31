# Anforderungen

Die IDs stehen auch in den Code-Kommentaren. Abgehakt heißt: in Velxio getestet oder an der Schaltung nachgesehen. Wer das war, steht unten in der Testtabelle. Der Originaltext mit den Tabellen 1 bis 3 steht in Moodle, die Zeiten daraus in `config.h`.

## A1 – Kreuzung aufbauen

- [x] **A1.1** Arduino Mega 2560 in Velxio, Kreuzung schematisch auf Breadboards wie Abbildung 1
- [x] **A1.2** Linksabbiegestreifen in jeder Zufahrt
- [x] **A1.3** Alle Signal-LEDs wie in Abbildung 1 angeordnet, Sondersignale wie Abbildung 2
- [x] **A1.4** Leitungen nebeneinander verlegt (Kreuzungen erlaubt)

## A2 – Verkehrs- und Fußgängerampel mit Anforderungstaster

- [x] **A2.1** Eine Richtung zeigt dauerhaft Grün, Verkehr und parallele Fußgänger (unsere Auslegung: E8)
- [x] **A2.2** Nach Anforderung durchläuft die Verkehrsampel die Phasen aus Abbildung 3 mit den Zeiten aus Tabelle 1
- [x] **A2.3** Taster nur kurz drücken, kein Halten nötig (Anforderung wird gespeichert)
- [x] **A2.4** Fußgängerampel ohne Anforderung Rot
- [x] **A2.5** Fußgänger Grün, sobald die Verkehrsampel Rot zeigt (Zeiten aus Tabelle 2)
- [x] **A2.6** 3 Sekunden bis zum Straßenseitenwechsel
- [x] **A2.7** Anforderungstaster ist gelb, einer an jeder Fußgängerampel (E15)
- [x] **A2.8** LCD 16x2 (I²C): Zeile 1 = Überwege N/S, Zeile 2 = Überwege W/O
- [x] **A2.9** Bei Rot nach Anforderung: Countdown bis Grün (`N/S: Gruen in 6s`)
- [x] **A2.10** Bei Grün: Countdown bis Rot (`W/O: Rot in 4s`)
- [x] **A2.11** Keine Zeitanzeige ohne Anforderung, im Nachtmodus und bei RTW (E22)
- [x] **A2.12** Buzzer an jeder Fußgängerampel (N/S und W/O je ein gemeinsamer Pin)
- [ ] **A2.13** Fußgänger Rot: langsames Tacken (ca. 1 Ton/s)
- [ ] **A2.14** Fußgänger Grün: schnelles Tacken (ca. 4 Töne/s)
- [ ] **A2.15** Nachtmodus: alle Buzzer aus

## A3 – Abbiegepfeile

- [x] **A3.1** Je Zufahrt ein grüner Pfeil links und rechts neben der Verkehrsampel
- [x] **A3.2** Pfeil erlaubt Abbiegen auch bei Rot der Zufahrt (E21)
- [x] **A3.3** Pfeil nur, wenn konfliktfrei (kreuzende/einmündende Ströme und betroffene Fußgänger Rot)
- [x] **A3.4** Pfeil erlischt mind. 3 s, bevor ein Konfliktstrom Grün bekommt
- [x] **A3.5** Konfliktmatrix erstellt → [konfliktmatrix.md](konfliktmatrix.md)

## A4 – Nachtschaltung

- [x] **A4.1** Schwarzer Taster schaltet den Nachtmodus ein und aus
- [x] **A4.2** Nacht: nur Gelb blinkt an allen Verkehrsampeln, Fußgängerampeln aus
- [x] **A4.3** Erst der Anforderungstaster schaltet die Ampeln wieder ein
- [x] **A4.4** Nacht: Abbiegepfeile aus

## A5 – Rettungswagen (RTW)

- [x] **A5.1** Ein roter RTW-Taster je Fahrtrichtung
- [x] **A5.2** Nur die Ampel der RTW-Richtung Grün, alle anderen Verkehrs- und Fußgängerampeln Rot
- [x] **A5.3** RTW hat höchste Priorität im Straßenverkehr (Anforderungen lösen währenddessen nichts aus)
- [x] **A5.4** Während RTW alle Abbiegepfeile aus

## A6 – Prioritäten

- [x] **A6.1** Anforderung während RTW/Nacht wird gemerkt und erst danach abgearbeitet
- [x] **A6.2** Grüne Ampeln laufen bei RTW sofort über Gelb auf Rot (außer der RTW-Richtung)

## B1 – Busampel (Bonus)

- [x] **B1.1** Busampel in der Westzufahrt mit 3 weißen LEDs (Halt, Halt zu erwarten, Fahrt frei)
- [x] **B1.2** Blauer Bus-Anmeldetaster
- [x] **B1.3** Ohne Anmeldung „Halt“
- [x] **B1.4** Nach Anmeldung „Fahrt frei“, sobald West Grün zeigt; bei Rot 3 s Vorlauf vor dem übrigen Verkehr
- [x] **B1.5** 5 s „Fahrt frei“ → 2 s „Halt zu erwarten“ → „Halt“
- [x] **B1.6** Nacht: Busampel aus; RTW: „Halt“

## B2 – Straßenbahn und Bahnübergang (Bonus)

- [x] **B2.1** Je Straßenrichtung ein Andreaskreuz mit Lichtzeichen (gelb, rot), je Gleis ein Straßenbahnsignal (3 weiße LEDs)
- [x] **B2.2** Alle 60 s eine Straßenbahn, abwechselnd aus West und Ost, Ablauf nach Tabelle 3
- [x] **B2.3** Straßenbahnsignal „Fahrt frei“ nur, solange die Lichtzeichen Rot zeigen
- [x] **B2.4** Vor dem Schließen räumt die Kreuzung den Bereich zwischen Gleis und Kreuzung (Schritte 1–2)
- [x] **B2.5** Schritte 2–7: alle Ströme in den Südarm Rot (geradeaus aus Nord, Pfeile Richtung Süd); nachts blinkt es weiter (E12)
- [x] **B2.6** Bahnübergang arbeitet immer, auch bei Nacht und RTW
- [x] **B2.7** Bahnübergang hat Vorrang: RTW über den geschlossenen Übergang wartet; RTW unterbricht den Bahnablauf nie

## So testen wir

| Aktion | Erwartet | Prüft | Ergebnis, Datum, wer |
|---|---|---|---|
| einschalten, eine Minute nichts drücken | 3 s alles Rot, dann West und Ost 10 s Grün, später Nord und Süd 10 s; dazwischen 2 s Gelb, 1 s Rot, 1 s Rot-Gelb; Fußgänger bleiben Rot | A2.1, A2.4, E1, E8 | ✅ 31.12., KI in Velxio |
| auf die Pfeile achten | ist das Grün einer Straße vorbei, leuchten 5,5 s ihre Linkspfeile und die Rechtspfeile der anderen Straße | A3.1–A3.4, E21 | ✅ 31.12., KI in Velxio |
| gelben Taster im Westen oder Osten kurz drücken | die Fußgänger gehen mit, wenn Nord und Süd dran sind, 1 s vor den Autos, 5 s lang; das LCD zählt erst `Gruen in …`, dann ab `Rot in 5s` | A2.2–A2.11 | ✅ 31.12., KI in Velxio |
| gelben Taster im Norden oder Süden drücken | genauso, wenn West und Ost dran sind | E15, A2.4, A2.9, A2.10 | ✅ 31.12., KI in Velxio |
| gelben Taster drücken, während die Straße daneben gerade Grün bekommen hat | die Fußgänger gehen sofort los | E15 | ✅ 31.12., KI in Velxio |
| dabei und bei Nacht zuhören (Velxio neuer als 12.12.2026) | Rot: 1 Ton/s, Grün: 4 Töne/s, Nacht: still | A2.12–A2.15 | offen |
| schwarzen Taster drücken, danach einen gelben; für alle acht wiederholen | Fußgänger gehen fertig, 2 s Gelb, 1 s Rot, dann blinkt alles gelb, Rest aus; dann gehen die Ampeln wieder an | A4, A6.1, B1.6 | ✅ 31.12., KI in Velxio |
| nachts einen roten Taster drücken | der RTW bekommt Grün | A5, A6.1 | ✅ 31.12., KI in Velxio |
| jeden roten Taster drücken | die anderen gehen über Gelb auf Rot, nur die RTW-Richtung hat mindestens 10 s Grün | A5, A6.2 | ✅ 31.12., KI in Velxio |
| während RTW den gelben Taster drücken | nichts, die Fußgänger kommen erst danach dran | A5.3, A6.1 | ✅ 31.12., KI in Velxio |
| blauen Taster drücken, wenn West Grün hat | 5 s Fahrt frei, 2 s Halt zu erwarten, Halt | B1.1–B1.5 | ✅ 31.12., KI in Velxio |
| blauen Taster drücken, wenn West Rot hat | der Bus fährt 3 s vor West | B1.4 | ✅ 31.12., KI in Velxio |
| zwei Bahnen abwarten (45 s und 105 s) | nach 4 s Süd Grün mit Pfeilen, 10 s Lichtzeichen Gelb, 13 s Rot, 15 bis 23 s Bahn frei, 27 s Ende; die zweite Bahn kommt vom anderen Gleis | A3, B2.1–B2.6 | ✅ 31.12., KI in Velxio |
| roten Taster drücken, solange die Bahn kommt | RTW aus Nord und Süd warten, bis der Übergang frei ist; aus Ost und West nur die ersten 10 s | B2.7 | ✅ 31.12., KI in Velxio |
| gelben Taster im Westen kurz vor der Bahn drücken | das LCD zählt durch, die Fußgänger kommen nach der Bahn dran | A2.9, E22 | ✅ 31.12., KI in Velxio |
