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

*Weitere Zeilen beim jeweiligen Meilenstein ergänzen.*
