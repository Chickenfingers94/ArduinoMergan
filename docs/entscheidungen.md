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
| E11 | Ein **Fußgängerzyklus wird vom Bahnübergang unterbrochen**, die Anforderung bleibt gemerkt und startet danach neu. Reicht die Zeit vor der nächsten Bahn nicht mehr für das ganze Fußgänger-Grün, startet er erst nach der Bahn. | Der Bahnablauf ist fest getaktet (alle 60 s) und darf sich nicht verschieben (B2.2). | KI | 💡 |
| E12 | **Bahn-Räumung nur im Tagbetrieb.** Bei Nacht blinkt die Kreuzung weiter, nur Lichtzeichen und Straßenbahnsignale laufen. Ausnahme: Wartet nachts ein RTW, wird auch dann geräumt. | B2.6 verlangt nur, dass der Bahnübergang selbst immer arbeitet. | KI | 💡 |
| E13 | **RTW wartet, bis der Bahnübergang frei ist.** | Einfache, sichere Auslegung von B2.7. Genauer wäre: nur RTW aus Nord/Süd warten (die fahren über das Gleis). | KI | 💡 |
| E14 | **RTW-Schaltung endet nach fester Zeit:** 4 s Umschalten + 10 s Grün (`ZEIT_RTW_GRUEN`). Weitere RTW-Taster werden gemerkt und kommen danach dran, auch aus derselben Richtung, sobald sie Grün hat. | Die Aufgabe nennt kein Ende. Eine feste Zeit braucht keinen weiteren Taster. | KI | 💡 |
| E15 | **Ein Anforderungstaster** für alle Überwege. | So steht es in der Aufgabe („Der Anforderungstaster“). | KI | 💡 |
| E16 | **Nacht beenden:** Der Anforderungstaster schaltet die Ampeln ein, danach läuft gleich ein Fußgängerzyklus. Der Nachttaster beendet die Nacht auch, aber ohne Zyklus. | A4.3 (Anforderungstaster schaltet ein), A6.1 (Anforderung bei Nacht wird danach abgearbeitet), A4.1 (Nachttaster schaltet ein und aus) | KI | 💡 |
| E17 | **Eine Busanmeldung bleibt gemerkt**, auch bei Nacht, RTW und Bahnübergang. Wird „Fahrt frei“ abgebrochen, bekommt der Bus danach neue 5 s. | wie bei den Fußgängern (E4) | KI | 💡 |
| E18 | **Mehrere LEDs und Buzzer hängen parallel an einem Pin.** | In Velxio geprüft. An echter Hardware wäre der Strom zu hoch ([hardware.md](hardware.md)). | KI, geprüft 28.12. | 💡 |
| E19 | **Ein gemeinsames Umschalten** für RTW, Bahnübergang und Rückkehr in den Grundzustand: 2 s Gelb, 1 s alles Rot, 1 s Rot-Gelb, dann Grün. | Zeiten aus Tabelle 1, zusammen 4 s wie Schritt 1 in Tabelle 3. Nur einmal zu erklären. | KI | 💡 |
| E20 | **Bus-Vorlauf:** Wartet ein Bus, endet der Fußgängerzyklus nach dem Fußgänger-Grün. Der Bus fährt nach 3 s, der übrige Verkehr 3 s später. Fußgänger starten erst, wenn der Bus fertig ist. Läuft der Zyklus schon, reicht das restliche Grün nicht für den Bus, er fährt danach mit Vorlauf. | B1.4 verlangt 3 s Vorlauf. Im normalen Zyklus liegt zwischen Fußgänger-Rot und Kfz-Grün nur 1 s. | KI | 💡 |
| E21 | **Abbiegepfeile leuchten nur bei der Bahn-Räumung** (Süd links und rechts). | In Variante A sind die Überwege N/S sonst immer Grün, jeder Pfeil hätte einen Konflikt. Mit der [Konfliktmatrix](konfliktmatrix.md) nachprüfen. | KI | 💡 |

## Offen

| Frage | Warum wichtig |
|---|---|
| Alle Punkte mit 💡 bestätigen oder ändern. | Sie sind im Code umgesetzt, aber noch nicht vom Team entschieden. |
| Reicht es, dass die Pfeile fast nie leuchten (E21)? | Folge von Variante A (E8). Mehr Pfeile gäbe es nur mit einem anderen Ablauf. |
| Zählt zum „überquerten Überweg“ auch der Überweg der eigenen Zufahrt? | Ein Rechtsabbieger aus Nord fährt erst über den Überweg Nord, dann über den Überweg West. Wir rechnen mit beiden. |
