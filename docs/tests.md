# Tests

Jeder Meilenstein wird in Velxio getestet, bevor er committet wird. Ein Test ist bestanden, wenn das Beobachtete genau dem Erwarteten entspricht. Danach wird die Anforderung in [anforderungen.md](anforderungen.md) abgehakt.

**So testen:** Simulation starten, Aktion ausführen, mit Stoppuhr oder Serieller Monitor (`Serial.println`) die Zeiten prüfen.

| Nr. | Anforderung | Aktion | Erwartet | Ergebnis | Datum, wer |
|---|---|---|---|---|---|
| T1a | A1.3 | `velxio/Lampentest.vlx` starten (schaltet jeden Ausgang 1 s ein, Pin im Seriellen Monitor) | jede LED und jeder Buzzer meldet sich einmal, am richtigen Platz wie in [hardware.md](hardware.md) | | |
| T1b | A1.3 | Projekt-Code mit Testzeilen am Ende von `setup()` starten: `kfz[NORD] = KFZ_ROT; kfz[OST] = KFZ_GELB; kfz[SUED] = KFZ_GRUEN; kfz[WEST] = KFZ_ROTGELB;` | nur Nord rot, Ost gelb, Süd grün, West rot und gelb leuchten; danach Testzeilen löschen | | |
| T2 | A2.1, E1 | Simulation starten, nichts drücken | West-Ost Grün, Nord-Süd Rot, Überwege N/S Grün, W/O Rot | | |
| T3 | A2.3 | Anforderungstaster kurz drücken | Zyklus startet, auch ohne Halten | | |
| T4 | A2.2, A2.5, A2.6 | Anforderungstaster drücken | Ablauf und Zeiten wie in [zeitablauf.md](zeitablauf.md) (Variante A) | | |
| T5 | A2.9 | Anforderungstaster drücken | LCD zeigt `W/O: Gruen in 6s` und zählt herunter | | |
| T6 | A2.10, A2.11 | nach T5 weiter zuschauen | bei Grün `W/O: Rot in 5s` und herunter, danach keine Zeit mehr | | |
| T7 | A2.13, A2.14 | Anforderungstaster drücken, zuhören | Überweg Rot: 1 Ton/s, Grün: 4 Töne/s (N/S ist immer Grün und tackt schnell) | | |
| T8 | A2.9 | nach dem Fußgänger-Grün, solange W-O Rot-Gelb oder gerade wieder Grün zeigt, noch einmal drücken | LCD zählt sofort bis zum nächsten Grün herunter (höchstens 12), ohne Sprung beim Start des neuen Zyklus | | |
| T9 | B2.1–B2.5 | 60 s warten | Ablauf nach Tabelle 3: West-Ost Rot, Süd Grün nach 4 s, Lichtzeichen Gelb nach 10 s, Rot nach 13 s, Bahn frei von 15 bis 23 s, alles vorbei nach 27 s | | |
| T10 | B2.2 | weitere 60 s warten | die zweite Bahn kommt vom anderen Gleis | | |
| T11 | A3.3, A3.4 | bei T9 auf die Pfeile achten | nur Süd links und rechts leuchten, und nur solange Süd Grün zeigt; danach dauert es 4 s bis West-Ost Grün | | |
| T12 | A4.1, A4.2, A4.4, A2.15, B1.6 | Nachttaster drücken | alle Kfz-Ampeln blinken gelb; Fußgänger, Pfeile, Bus und Buzzer aus | | |
| T13 | A4.3, A6.1 | bei Nacht den Anforderungstaster drücken | Ampeln gehen über Gelb und Rot in den Grundzustand, danach läuft der Zyklus | | |
| T14 | A5.1, A5.2, A6.2 | im Grundzustand jeden RTW-Taster einmal testen | andere Ampeln sofort Gelb, dann Rot; nur die RTW-Richtung wird Grün (Ost und West bleiben Grün) | | |
| T15 | A5.3, A6.1 | während RTW den Anforderungstaster drücken | nichts passiert; nach dem RTW startet der Zyklus | | |
| T16 | B1.4, B1.5 | im Grundzustand den Bustaster drücken | sofort Fahrt frei, nach 5 s Halt zu erwarten, nach weiteren 2 s Halt | | |
| T17 | B1.4 | Anforderung drücken und bei Fußgänger-Grün den Bustaster | der Bus bekommt 3 s vor West Fahrt frei | | |
| T18 | B2.6, B2.7 | RTW-Taster drücken, während der Bahnübergang zu ist; danach dasselbe bei Nacht | der RTW wartet, bis der Bahnübergang frei ist; die Bahn läuft ungestört | | |
| T19 | A2.9 | bei Nacht den Anforderungstaster drücken und auf das LCD achten | `N/S: Gruen in 4s` und `W/O: Gruen in 15` zählen gleich herunter (nicht kurz vor einer Bahn testen) | | |
