# Tests

Jeder Meilenstein wird in Velxio getestet, bevor er committet wird. Ein Test ist bestanden, wenn das Beobachtete genau dem Erwarteten entspricht. Danach wird die Anforderung in [anforderungen.md](anforderungen.md) abgehakt.

**So testen:** Simulation starten, Aktion ausführen, mit Stoppuhr oder Serieller Monitor (`Serial.println`) die Zeiten prüfen.

| Nr. | Anforderung | Aktion | Erwartet | Ergebnis | Datum, wer |
|---|---|---|---|---|---|
| T1 | A1.3 | Simulation starten | alle LEDs sind verdrahtet und lassen sich einzeln schalten | | |
| T2 | A2.1, E1 | Simulation starten, nichts drücken | West-Ost Grün, Nord-Süd Rot, Überwege N/S Grün, W/O Rot | | |
| T3 | A2.3 | Anforderungstaster kurz drücken | Zyklus startet, auch ohne Halten | | |
| T4 | A2.2, A2.5, A2.6 | Anforderungstaster drücken | Ablauf und Zeiten wie in [zeitablauf.md](zeitablauf.md) (Variante nach E8) | | |
| T5 | A2.9 | Anforderungstaster drücken | LCD zeigt `W/O: Gruen in 6s` und zählt herunter | | |

*Weitere Zeilen beim jeweiligen Meilenstein ergänzen (M3: LCD, M4: Buzzer, …).*
