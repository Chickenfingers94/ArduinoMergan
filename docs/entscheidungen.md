# Entscheidungen

Was die Aufgabe offen lässt, legen wir hier fest. Im Code steht die Nummer, z. B. `// E5`.

✅ entschieden, mit Name und Datum. „KI für Lennart“ heißt: Lennart hat die KI gebeten, zu entscheiden.

| Nr. | Entscheidung | Warum | |
|---|---|---|---|
| E1 | Beim Einschalten ist erst 3 s alles Rot. Dann haben West und Ost zuerst Grün, genauso nach jeder Bahn. Die erste Bahn kommt nach 45 s, danach alle 60 s. | Abbildung 1 zeigt West-Ost Grün; direkt mit Grün zu starten wäre gefährlich | ✅ Ole, 28.12.; „erst alles Rot“: Lennart, 31.12. |
| E2 | Nord und Süd haben eigene Pins | RTW und Bahn schalten nur eine Zufahrt | ✅ KI für Lennart, 30.12. |
| E3 | Zwei Fußgängergruppen: N/S und W/O | passt zu den zwei LCD-Zeilen | ✅ KI für Lennart, 30.12. |
| E4 | Vorrang: Bahn > RTW > Nacht > Normalbetrieb; der Rest wird gemerkt | B2.7, A5.3, A6.1 | ✅ KI für Lennart, 30.12. |
| E5 | „3 s bis zum Straßenseitenwechsel“ = 2 s Gelb + 1 s alles Rot | geht mit Tabelle 1 genau auf. Eine Extra-Wartezeit vor Gelb gibt es nicht mehr, weil sich die Straßen sowieso abwechseln (E8). | ✅ KI für Lennart, 31.12.; vorher Ole, 28.12.: 3 s warten vor Gelb |
| E6 | `millis()` statt `delay()` | alles läuft gleichzeitig weiter | ✅ KI für Lennart, 30.12. |
| E7 | Pflicht + B1 + B2 | dadurch entfällt die Dokumentation | ✅ Team, 08.12. |
| E8 | Ein fester Fahrplan, jede Minute gleich: Bahn (Süd räumt), West-Ost 10 s Grün, deren Linksabbieger, Nord-Süd 10 s Grün, deren Linksabbieger. „Eine Richtung zeigt dauerhaft Grün“ heißt bei uns: Die Straßen wechseln sich ab, beide gleich lang. | so machen es echte Kreuzungen mit Linkspfeilen: vier Phasen in fester Reihenfolge. 10 s statt der 5 s aus Tabelle 1, weil jede Straße wegen der Bahn nur einmal pro Minute dran ist. Dafür wartet man bis zu 50 s. | ✅ Lennart, 31.12. (Ablauf: KI); vorher Ole, 28.12.: Nord-Süd bleibt Rot |
| E9 | Eine `.h`-Datei je Block; Merk-Variablen statt Event Queue | aus Lennarts Entwurf mit Supervisor, vereinfacht | ✅ Lennart, 15.12. |
| E10 | Deutsche Namen im Code | leichter zu erklären | ✅ Team, 15.12. |
| E11 | Nach einem RTW oder der Nacht geht es dort weiter, wo der Fahrplan gerade steht. Ist die Phase fast vorbei (unter 7,5 s), behält der RTW sein Grün bis zur nächsten. | so blitzt nie kurz Grün auf und niemand steht grundlos | ✅ KI für Lennart, 31.12. |
| E12 | Nachts blinkt die Kreuzung weiter, wenn die Bahn kommt; geräumt wird nur am Tag. Beim Einschalten der Nacht gehen Fußgänger noch fertig und Süd räumt noch die Gleise, dann 2 s Gelb und 1 s Rot, erst dann blinkt es. | nachts blinkt laut Aufgabe „nur die gelbe Lampe“; B2.6 verlangt nur den Bahnübergang selbst. Niemand soll mitten auf der Straße stehen. | ✅ KI für Lennart, 31.12.; sanfter Übergang: Lennart, 31.12. |
| E13 | RTW aus Nord und Süd warten, bis die Bahn durch ist. Aus Ost und West warten sie am Tag nur, bis Süd seine 10 s zum Räumen hatte. | Kurz vor der Bahn startet kein RTW mehr, wenn er dann nicht mindestens 3,5 s Grün hätte (nachts gilt das nur für Nord und Süd). Unterbricht ihn die Bahn bei Grün, gilt er als durch. Nur Nord und Süd fahren über die Gleise. Biegt jemand aus West oder Ost nach Süden ab, wartet er an der Haltlinie vor den Gleisen. | ✅ KI für Lennart, 31.12. |
| E14 | RTW: 4 s umschalten + 10 s Grün; RTW aus anderen Richtungen kommen danach. Nochmal drücken während seiner Schaltung bewirkt nichts. | die Aufgabe nennt kein Ende | ✅ KI für Lennart, 31.12. |
| E15 | Acht gelbe Taster, einer an jeder Fußgängerampel. West/Ost teilen sich A0, Nord/Süd A7. Überall gilt: Grün gibt es nur auf Knopfdruck, für 5 s. Fußgänger gehen 1 s vor den Autos daneben los; wer später drückt, darf noch mit, wenn die 5 s reichen. | wer rüber will, braucht den Knopf an seinem Mast, und der soll auch etwas bewirken (A2.4) | ✅ Lennart, 31.12. (Ablauf: KI); vorher ging Nord/Süd immer mit |
| E16 | Jeder gelbe Taster beendet die Nacht, der schwarze auch | die Aufgabe widerspricht sich hier: A4.1 und A4.3 | ✅ KI für Lennart, 30.12. |
| E17 | Eine Busanmeldung bleibt gemerkt; bricht ein RTW die Fahrt ab, bekommt der Bus neue 5 s. Passen die 5 s nicht mehr in die West-Ost-Phase, fährt er in der nächsten Minute. Nachts wird die Anmeldung gelöscht. | sonst wären es keine 5 s Fahrt frei (B1.5). Nachts ist die Busampel aus und der Bus fährt ohne sie; nach dem Aufwecken wäre er längst weg. | ✅ KI für Lennart, 31.12.; Nacht: Lennart, 31.12. |
| E18 | Mehrere LEDs an einem Pin | spart Pins; 560-Ω-Widerstände halten den Strom unter 20 mA je Pin | ✅ KI für Lennart, 30.12. |
| E19 | Ein Umschalten für alle: 2 s Gelb, 1 s Rot, 1 s Rot-Gelb, Grün | 4 s wie in Tabelle 3, nur einmal zu erklären | ✅ KI für Lennart, 30.12. |
| E20 | Der Bus kommt nur aus Westen, dort ist die Busspur. Er fährt 3 s vor West. West und Ost haben dann 8 s statt 10 s Grün. | B1.1, B1.4 | ✅ KI für Lennart, 31.12. |
| E21 | Ist das Grün einer Straße vorbei, leuchten 5,5 s ihre Linkspfeile und die Rechtspfeile der anderen Straße. Süd links und rechts leuchten außerdem beim Räumen für die Bahn. | so ist es in echt: Der Gegenverkehr steht, also können die Linksabbieger sicher weg. Neben normalem Grün käme immer jemand in die Quere, siehe [Konfliktmatrix](konfliktmatrix.md). | ✅ Lennart, 31.12. (Ablauf: KI) |
| E22 | Das LCD zählt auch über die Bahn hinweg | der Fahrplan steht fest, also auch die Zeit. Nur Nacht und RTW lassen die Zeile leer. Meldet sich nach dem Drücken noch ein Bus an, kann die Zeit um 2 s springen. | ✅ KI für Lennart, 31.12. |
