# Aufgabenstellung (Originaltext)

> Wörtliche Kopie der Aufgabenstellung aus Moodle (Kurs ITS25-1_LF7_MER, Aktivität „Projektarbeit“).
> Nur die Formatierung wurde angepasst (Überschriften, Listen, Tabellen, Bildunterschriften). Der Inhalt ist unverändert.
> Die strukturierte Fassung mit Anforderungs-IDs steht in der [README](../README.md#anforderungen).

## Abgabe

- **Projekt:** Velxio-Projekt als `.vlx`-Datei, Dateiname `2026-12-20_Projekt_Vorname-Nachname.vlx`
- **Dokumentation:** als PDF und DOCX, Dateiname `2026-12-20_Dokumentation_Vorname-Nachname.pdf` bzw. `.docx` (entfällt, wenn Sie beide Bonusaufgaben vollständig umsetzen)

## Arbeitsauftrag

### 1. Kreuzung aufbauen

- Entwerfen Sie auf Grundlage eines Arduino Mega 2560 eine Verkehrskreuzung (siehe Abbildung 1) mithilfe des Simulators Velxio.
- Die Verkehrskreuzung ist mit Steckplatinen (Breadboards) schematisch abzubilden wie in Abbildung 1.
- Die Kreuzung hat in jeder Zufahrt einen eigenen Fahrstreifen für Linksabbieger. Busspur, Straßenbahn und Bahnübergang gehören zu den Bonusaufgaben und werden nur bei deren Bearbeitung aufgebaut.
- Die LEDs aller Signale (Verkehrs- und Fußgängerampeln, Abbiegepfeile, Bus- und Straßenbahnsignale, Lichtzeichen am Bahnübergang) sind entsprechend der Abbildung 1 anzuordnen. Die Bedeutung der Sondersignale zeigt Abbildung 2.
- Alle Verbindungsleitungen müssen nebeneinander verlegt werden (Leitungskreuzungen sind erlaubt).
- Nutzen Sie die Dokumentation von Velxio, um detaillierte Informationen zu erhalten.

<p align="center">
  <img width="660" alt="Abbildung 1: Verkehrskreuzung" src="https://github.com/user-attachments/assets/47c20411-0775-4ba4-b1ce-bfa7fbc33960" /><br>
  <em>Abbildung 1: Verkehrskreuzung mit Legende</em>
</p>

<p align="center">
  <img width="500" alt="Abbildung 2: Sondersignale" src="https://github.com/user-attachments/assets/1aeb6e5c-8026-429a-8ddc-5865527d021b" /><br>
  <em>Abbildung 2: Bedeutung der Sondersignale</em>
</p>

### 2. Verkehrs- und Fußgängerampel mit Anforderungstaster

Ergänzen Sie die Verkehrskreuzung mit Verkehrs- und Fußgängerampeln sowie einem Anforderungstaster für Fußgänger.

#### Verkehrsampel

- Die Verkehrs- und Fußgängerampel für eine Richtung zeigt dauerhaft grün (entsprechend der Fahrtrichtung).
- Nach Betätigung des Anforderungstasters durchläuft die Verkehrsampel die Phasen wie in Abbildung 3 mit den Zeiten aus Tabelle 1.

#### Fußgängerampel mit Anforderungstaster

- Der Taster muss nur betätigt werden, es gibt keine Haltedauer für den gedrückten Zustand.
- Die Fußgängerampel zeigt, ohne dass Fußgänger Grün anfordern, Rot an (entsprechend der Fahrtrichtung).
- Nach Betätigung des Anforderungstasters wechselt die Fußgängerampel auf Grün, wenn die Verkehrsampel auf Rot wechselt (Zeiten aus Tabelle 2).
- Die Zeit bis zum Straßenseitenwechsel beträgt 3 Sekunden.
- Der Anforderungstaster hat die Farbe gelb.

#### Anzeige für Fußgänger

- Ergänzen Sie ein Display (LCD 16x2 mit I²C-Anschluss), das für beide Richtungen anzeigt, wann die Fußgängerampeln wieder Grün bzw. Rot werden.
- Zeile 1 gilt für die Fußgängerüberwege im Norden und Süden der Kreuzung, Zeile 2 für die Fußgängerüberwege im Westen und Osten (siehe Abbildung 1).
- Zeigt die Fußgängerampel Rot, zählt die Zeile nach Betätigung des Anforderungstasters die Sekunden bis Grün herunter (z. B. `N/S: Gruen in 6s`).
- Zeigt die Fußgängerampel Grün, zählt die Zeile die Sekunden bis Rot herunter (z. B. `W/O: Rot in 4s`).
- Solange keine Anforderung vorliegt oder die Zeit noch nicht feststeht (Nachtmodus, RTW-Schaltung), zeigt die Zeile keine Zeit an.

#### Akustische Signale (Blindenampel)

Blindenampeln helfen blinden und sehbehinderten Menschen mit akustischen Signalen, die Straße sicher zu überqueren. Ergänzen Sie die Fußgängerampeln entsprechend.

- Ergänzen Sie an jeder Fußgängerampel einen Buzzer. Die Buzzer der Überwege Nord/Süd bzw. West/Ost dürfen jeweils an einem gemeinsamen Pin angeschlossen werden.
- Auffindesignal: Solange die Fußgängerampel Rot zeigt, gibt der Buzzer ein langsames, gleichmäßiges Tacken aus (z. B. ein kurzer Ton pro Sekunde). So finden blinde Menschen den Ampelmast.
- Freigabesignal: Während der Grünphase gibt der Buzzer ein schnelles Tacken aus (z. B. vier kurze Töne pro Sekunde). Es zeigt an, dass die Straße überquert werden darf.
- Im Nachtmodus sind alle akustischen Signale aus, damit Anwohner nicht gestört werden.

Echte Blindenampeln passen zusätzlich ihre Lautstärke an die Umgebung an und geben Vibrationssignale oder tastbare Pfeile am Anforderungstaster aus. Diese Funktionen werden in der Simulation nicht umgesetzt.

<p align="center">
  <img width="440" alt="Abbildung 3: Ampelphasen" src="https://github.com/user-attachments/assets/e32bfa4c-d8d7-4630-bae9-6490cfeb854c" /><br>
  <em>Abbildung 3: Phasen der Verkehrsampel (1 Rot, 2 Rot-Gelb, 3 Grün, 4 Gelb)</em>
</p>

*Tabelle 1: Zeiten der Verkehrsampel*

| Ampelphase für Verkehrsampel | Zeit in Sekunden |
|---|---:|
| Sicherheitszone (Verkehrs- und Fußgängerampel zeigen rot) | 1 |
| Rot | 5 |
| Rot-Gelb | 1 |
| Grün | 5 |
| Gelb | 2 |

*Tabelle 2: Zeiten der Fußgängerampel*

| Ampelphase für Fußgängerampel | Zeit in Sekunden |
|---|---:|
| Sicherheitszone (Verkehrs- und Fußgängerampel zeigen rot) | 1 |
| Grün | 5 |
| Rot | 7 |

### 3. Abbiegepfeile

- Ergänzen Sie in jeder Zufahrt neben der Verkehrsampel je einen grünen Abbiegepfeil für Rechtsabbieger und für Linksabbieger (einfeldiger Signalgeber mit grüner LED, Abbildung 2).
- Leuchtet ein Abbiegepfeil, dürfen Fahrzeuge nur in Pfeilrichtung abbiegen, auch wenn die Verkehrsampel der Zufahrt Rot zeigt.
- Ein Abbiegepfeil darf nur leuchten, wenn das Abbiegen konfliktfrei ist: Alle Verkehrsströme, die den Abbiegeweg kreuzen oder in denselben Fahrstreifen einfahren, und die Fußgängerampel des überquerten Überwegs zeigen Rot.
- Ein Abbiegepfeil erlischt mindestens 3 Sekunden, bevor ein kreuzender Verkehrsstrom oder die betroffenen Fußgänger Grün erhalten.
- Ermitteln Sie mit einer Konfliktmatrix, wann welcher Abbiegepfeil leuchten darf, und nehmen Sie die Konfliktmatrix in Ihre Dokumentation auf.

### 4. Nachtschaltung

- Für die Aktivierung und Deaktivierung des Nachtmodus ist ein Taster einzubauen.
- Während der Nachtschaltung blinkt nur die gelbe Lampe (an allen Verkehrsampeln), die Fußgängerampel ist ausgeschaltet.
- Erst durch Betätigung des Anforderungstasters werden die Verkehrs- und Fußgängerampeln wieder eingeschaltet.
- Die Abbiegepfeile sind im Nachtmodus aus.
- Der Taster für die Nachtschaltung hat die Farbe schwarz.

### 5. Ampelschaltung für Rettungswagen

Ergänzen Sie die Schaltung mit einer „Grünen Welle“ für Rettungswagen (RTW).

- Für die temporäre Aktivierung der RTW-Ampelschaltung ist ein Taster für jede Fahrtrichtung einzubauen („RTW-Taster“).
- Bei Betätigung des RTW-Tasters wird nur die Verkehrsampel für die Fahrtrichtung des RTW auf Grün und alle anderen Verkehrs- und Fußgängerampeln auf Rot geschaltet.
- Die Sonderschaltung hat im Straßenverkehr die höchste Priorität (d. h. währenddessen initiieren betätigte Anforderungstaster keine Ampelschaltung für Fußgänger).
- Während der Sonderschaltung sind alle Abbiegepfeile aus.
- Der Taster für die RTW-Ampelschaltung hat die Farbe rot.

### 6. Prioritätsbehandlung

- Wenn die RTW-Ampelschaltung aktiv ist, kann der Anforderungstaster für die Fußgängerampel betätigt werden. Die jeweiligen Ampelphasen werden aber erst durchlaufen, wenn die RTW-Ampelschaltung inaktiv ist (gleiches gilt für den Nachtmodus).
- Ampeln, die Grün anzeigen, durchlaufen sofort nach Aktivierung der RTW-Ampelschaltung die jeweiligen Phasen und wechseln auf Rot (bis auf die Ampel, aus der der RTW kommt).

### 7. Dokumentation

Dokumentieren Sie die Planung und Umsetzung Ihrer Projektarbeit. Die Anforderungen an Formalia und Inhalt der Dokumentation sowie deren Bewertung finden Sie in den Bewertungskriterien (Kapitel 3). Die Bewertungskriterien finden Sie auf der Startseite des Kurses.

Setzen Sie beide Bonusaufgaben vollständig um, entfällt die Dokumentation.

## Bonusaufgaben

Die Bonusaufgaben B1 und B2 sind freiwillig. Setzen Sie beide vollständig um, müssen Sie keine Dokumentation abgeben. Für die Bonusaufgaben ergänzen Sie die Kreuzung um die Busspur, die Straßenbahn und den Bahnübergang aus Abbildung 1.

### B1. Busampel

- Die Busspur in der Westzufahrt erhält eine eigene Busampel mit drei weißen LEDs (Abbildung 2): waagerechter Balken für „Halt“, Punkt für „Halt zu erwarten“ und senkrechter Balken für „Fahrt frei“.
- Ein Bus-Anmeldetaster simuliert die Funkanmeldung eines Busses. Der Taster hat die Farbe blau.
- Ohne Anmeldung zeigt die Busampel „Halt“.
- Nach der Anmeldung zeigt die Busampel „Fahrt frei“, sobald die Verkehrsampel der Westzufahrt Grün zeigt. Zeigt sie Rot, erhält der Bus 3 Sekunden vor den übrigen Fahrzeugen der Westzufahrt „Fahrt frei“ (Vorlauf), damit er vor ihnen losfahren kann.
- Nach 5 Sekunden „Fahrt frei“ zeigt die Busampel 2 Sekunden „Halt zu erwarten“ und anschließend wieder „Halt“.
- Im Nachtmodus ist die Busampel aus. Während der RTW-Schaltung zeigt sie „Halt“.

### B2. Straßenbahn und Bahnübergang

Im Süden kreuzt eine Straßenbahn auf einem eigenen Bahnkörper die Straße. Ein solcher Bahnübergang ist mit Andreaskreuzen gekennzeichnet, die Straßenbahn hat dort Vorrang. Gesichert wird er durch Lichtzeichen, die erst Gelb und dann Rot zeigen.

- Bauen Sie den Bahnübergang wie in Abbildung 1 auf: je Fahrtrichtung der Straße ein Andreaskreuz mit Lichtzeichen (gelbe und rote LED) und je Gleis ein Straßenbahnsignal mit drei weißen LEDs (Abbildung 2).
- Alle 60 Sekunden überquert eine Straßenbahn den Bahnübergang, abwechselnd aus Westen und aus Osten. Der Ablauf ist in Tabelle 3 festgelegt.
- Das Straßenbahnsignal zeigt „Fahrt frei“ nur, solange die Lichtzeichen für den Straßenverkehr Rot zeigen.
- Stau vermeiden: Wartende Fahrzeuge dürfen nicht auf den Gleisen stehen. Vor dem Schließen räumt die Kreuzungsampel deshalb den Bereich zwischen Bahnübergang und Kreuzung (Tabelle 3, Schritte 1 und 2).
- Solange der Bahnübergang geschlossen ist (Schritte 2 bis 7), zeigen alle Ströme Rot, die in den Südarm einfahren (geradeaus aus Norden, Abbiegepfeile in Richtung Süden). Alle anderen Ströme dürfen nach den üblichen Regeln Grün erhalten.
- Bahnübergang und Straßenbahnsignale arbeiten immer, auch im Nachtmodus und während der RTW-Schaltung.
- Der Bahnübergang hat immer Vorrang. Eine RTW-Schaltung, die Fahrzeuge über den geschlossenen Bahnübergang führen würde, wird erst ausgeführt, wenn der Bahnübergang wieder frei ist. Eine RTW-Schaltung darf den Ablauf am Bahnübergang nicht unterbrechen.

*Tabelle 3: Ablauf am Bahnübergang (Beginn alle 60 Sekunden)*

| Schritt | Zustand | Zeit in Sekunden |
|---:|---|---:|
| 1 | Kreuzung umschalten: Die Ost-West-Richtung wechselt über Gelb und die Sicherheitszone auf Rot, die Südzufahrt über Rot-Gelb auf Grün (Zeiten aus Tabelle 1). | 4 |
| 2 | Räumen: Die Südzufahrt zeigt Grün, damit Fahrzeuge zwischen Bahnübergang und Kreuzung abfließen. Alle Ströme in den Südarm zeigen Rot. | 6 |
| 3 | Lichtzeichen am Bahnübergang zeigen Gelb. | 3 |
| 4 | Lichtzeichen zeigen Rot, Straßenbahnsignal zeigt „Halt“ (Sicherheitszeit). | 2 |
| 5 | Straßenbahnsignal zeigt „Fahrt frei“, die Straßenbahn überquert den Bahnübergang. | 8 |
| 6 | Straßenbahnsignal zeigt „Halt zu erwarten“, Lichtzeichen bleiben Rot. | 2 |
| 7 | Straßenbahnsignal zeigt „Halt“, Lichtzeichen bleiben Rot (Räumzeit der Straßenbahn). | 2 |
| 8 | Lichtzeichen aus, der Bahnübergang ist frei. Die Kreuzung kehrt in den Grundzustand zurück. | bis zum nächsten Zyklus |
