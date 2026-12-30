# Entscheidungen

Was die Aufgabe offen lässt, legen wir hier fest. Im Code steht die Nummer, z. B. `// E5`.

✅ entschieden, mit Name und Datum. „KI für Lennart“ heißt: Lennart hat die KI gebeten, zu entscheiden.

| Nr. | Entscheidung | Warum | |
|---|---|---|---|
| E1 | Grundzustand: West-Ost Grün, Nord-Süd Rot | so zeigt es Abbildung 1 | ✅ Ole, 28.12. |
| E2 | Nord und Süd haben eigene Pins | RTW und Bahn schalten nur eine Zufahrt | ✅ KI für Lennart, 30.12. |
| E3 | Zwei Fußgängergruppen: N/S und W/O | passt zu den zwei LCD-Zeilen | ✅ KI für Lennart, 30.12. |
| E4 | Vorrang: Bahn > RTW > Nacht > Fußgänger > Grundzustand; der Rest wird gemerkt | B2.7, A5.3, A6.1 | ✅ KI für Lennart, 30.12. |
| E5 | „3 s bis zum Straßenseitenwechsel“ = Wartezeit vor Gelb | 3 + 2 + 1 = 6 s, wie im LCD-Beispiel | ✅ Ole, 28.12. |
| E6 | `millis()` statt `delay()` | alles läuft gleichzeitig weiter | ✅ KI für Lennart, 30.12. |
| E7 | Pflicht + B1 + B2 | dadurch entfällt die Dokumentation | ✅ Team, 08.12. |
| E8 | Fußgängerzyklus unterbricht nur West-Ost, Nord-Süd bleibt Rot | nur so passen Tabelle 1 und 2 (sonst 10 s statt 5 s Rot) | ✅ Ole, 28.12. |
| E9 | Eine `.h`-Datei je Block; Merk-Variablen statt Event Queue | aus Lennarts Entwurf mit Supervisor, vereinfacht | ✅ Lennart, 15.12. |
| E10 | Deutsche Namen im Code | leichter zu erklären | ✅ Team, 15.12. |
| E11 | Die Bahn unterbricht den Fußgängerzyklus, er startet danach neu. Reicht die Zeit vor der Bahn nicht, startet er erst danach. | die Bahn kommt fest alle 60 s | ✅ KI für Lennart, 30.12. |
| E12 | Nachts blinkt die Kreuzung weiter, wenn die Bahn kommt; nur mit RTW wird geräumt | B2.6 verlangt nur den Bahnübergang selbst | ✅ KI für Lennart, 30.12. |
| E13 | Jeder RTW wartet, bis die Bahn durch ist | einfach und sicher; genau genommen müssten nur Nord und Süd warten | ✅ KI für Lennart, 30.12. |
| E14 | RTW: 4 s umschalten + 10 s Grün; RTW aus anderen Richtungen kommen danach; ein zweiter Druck für dieselbe Richtung zählt erst nach der Schaltung | die Aufgabe nennt kein Ende | ✅ KI für Lennart, 30.12. |
| E15 | Ein Anforderungstaster für alle Überwege | die Aufgabe nennt nur einen | ✅ KI für Lennart, 30.12. |
| E16 | Gelber Taster beendet die Nacht und startet den Zyklus, schwarzer Taster beendet sie nur | A4.1, A4.3, A6.1 | ✅ KI für Lennart, 30.12. |
| E17 | Eine Busanmeldung bleibt gemerkt; wird die Fahrt abgebrochen, bekommt der Bus neue 5 s | wie bei den Fußgängern | ✅ KI für Lennart, 30.12. |
| E18 | Mehrere LEDs an einem Pin | spart Pins; 560-Ω-Widerstände halten den Strom unter 20 mA je Pin | ✅ KI für Lennart, 30.12. |
| E19 | Ein Umschalten für alle: 2 s Gelb, 1 s Rot, 1 s Rot-Gelb, Grün | 4 s wie in Tabelle 3, nur einmal zu erklären | ✅ KI für Lennart, 30.12. |
| E20 | Der Bus fährt 3 s vor West. Fußgänger warten, bis er fertig ist; läuft ihr Zyklus schon, wartet der Bus. | B1.4 | ✅ KI für Lennart, 30.12. |
| E21 | Pfeile leuchten nur für Süd, solange die Bahn kommt | sonst sind die Überwege N/S Grün (Folge von E8); siehe [Konfliktmatrix](konfliktmatrix.md) | ✅ KI für Lennart, 30.12. |
| E22 | Kommt die Bahn vor dem Fußgängerzyklus, zeigt das LCD so lange keine Zeit | die Zeit steht erst fest, wenn die Bahn durch ist, wie bei Nacht und RTW | ✅ KI für Lennart, 30.12. |
