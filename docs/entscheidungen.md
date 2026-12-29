# Entscheidungen

Alles, was nicht direkt aus der Aufgabenstellung folgt, wird hier festgehalten. Im Code verweisen wir auf die Nummer, z. B. `// E5`.

**Status:** ✅ vom Team entschieden · 💡 Vorschlag, noch zu bestätigen · ❓ offen (Lehrkraft fragen)

## Entschieden und vorgeschlagen

| Nr. | Entscheidung | Begründung | Herkunft | Status |
|---|---|---|---|---|
| E1 | **Grundzustand:** West-Ost Grün, Nord-Süd Rot; Überwege N/S Grün, W/O Rot. | Abbildung 1 zeigt diesen Zustand. B2 Schritt 1 beginnt mit „Ost-West wechselt auf Rot“. | KI, bestätigt Ole 28.12. | ✅ |
| E2 | Nord- und Südampel bekommen **eigene Pins**. | RTW (A5.2) und Bahnübergang (B2) schalten nur eine Zufahrt Grün. | KI | 💡 |
| E3 | Fußgängerampeln in **zwei Gruppen** (N/S, W/O), je 4 Ampeln an einem Pin-Paar. | passt zu den zwei LCD-Zeilen (A2.8) und den zwei Buzzer-Pins (A2.12) | KI | 💡 |
| E4 | **Priorität:** Bahnübergang > RTW > Nacht > Fußgänger > Grundzustand. Niedrigere Anforderungen werden gemerkt, nicht verworfen. | B2.7, A5.3, A6.1 | KI | 💡 |
| E5 | **3 s bis zum Straßenseitenwechsel** = Wartezeit nach dem Tastendruck bis Gelb. | 3 s + 2 s Gelb + 1 s Sicherheitszone = 6 s, genau das LCD-Beispiel `Gruen in 6s` | KI, bestätigt Ole 28.12. | ✅ |
| E6 | Steuerung als **Zustandsautomat mit `millis()`**, kein `delay()`. | Taster, LCD, Buzzer und Bahnübergang müssen gleichzeitig weiterlaufen. | KI | 💡 |
| E7 | **Umfang:** Pflicht + B1 + B2, dadurch entfällt die Dokumentation. | Bonus ersetzt die Doku | Team, 08.12. | ✅ |
| E8 | **Fußgängerzyklus Variante A:** nur West-Ost wird unterbrochen, Nord-Süd bleibt Rot. | passt genau zu Tabelle 1 und 2; bei B wäre West-Ost 10 s statt 5 s Rot ([zeitablauf.md](zeitablauf.md)) | Empfehlung KI, bestätigt Ole 28.12. | ✅ |
| E9 | **Architektur:** ein Modul je `.h`-Datei, alle in einer `.ino`; Merk-Variablen statt Event Queue. | Supervisor, Prioritäten und Failsafe aus Lennarts Entwurf bleiben; Queue, Klassen und `extern` fallen weg ([architektur.md](architektur.md)). | Lennart + KI, 15.12. | ✅ |
| E10 | **Deutsche Bezeichner** im Code. | passt zur Aufgabe und zur Erklärung im Unterricht | Team, 15.12. | ✅ |
| E11 | Ein **Fußgängerzyklus wird vom Bahnübergang unterbrochen**, die Anforderung bleibt gemerkt und startet danach neu. | Der Bahnablauf ist fest getaktet (alle 60 s) und darf sich nicht verschieben (B2.2). | KI | 💡 |
| E12 | **Bahn-Räumung nur im Tagbetrieb.** Bei Nacht blinkt die Kreuzung weiter, nur Lichtzeichen und Straßenbahnsignale laufen. | B2.6 verlangt nur, dass der Bahnübergang selbst immer arbeitet. | KI | 💡 |
| E13 | **RTW wartet, bis der Bahnübergang frei ist.** | Einfache, sichere Auslegung von B2.7. Genauer wäre: nur RTW aus Nord/Süd warten (die fahren über das Gleis). | KI | 💡 |

## Offen

| Nr. | Frage | Vorschlag |
|---|---|---|
| E14 | Wie endet die RTW-Schaltung? | nach fester Zeit (`ZEIT_RTW_GRUEN` = 10 s) |
| E15 | Ein Anforderungstaster für alle Überwege oder einer je Gruppe? | einer (so steht es in der Aufgabe) |
| E16 | Nacht beenden per Anforderungstaster: direkt Grundzustand oder gleich Fußgängerzyklus? | Grundzustand |
| E17 | Bleibt eine Busanmeldung während Nacht oder RTW gemerkt? | ja, wie die Fußgängeranforderung |
| E18 | Dürfen mehrere LEDs oder Buzzer parallel an einem Pin hängen? | ja, in Velxio prüfen |
