# KI-Protokoll

Wir nutzen KI (Claude) als Werkzeug. Hier steht, wofür, und was wir übernommen, geändert oder verworfen haben. Neue Einträge unten anhängen.

| Datum | Wer | Anfrage | Ergebnis der KI | Was wir daraus gemacht haben |
|---|---|---|---|---|
| 08.12.2026 | Lennart | kopierte Aufgabenstellung aufbereiten, Projekt mit Diagrammen planen | README mit Anforderungs-IDs; Pinbelegung, Zustandsdiagramme, Zeitablauf (2 Varianten), Vorlage Konfliktmatrix | als Entwurf übernommen; Auslegungen stehen als Vorschläge E1–E6 in [entscheidungen.md](entscheidungen.md); Konfliktmatrix füllen wir selbst |
| 15.12.2026 | Lennart | eigenen Architekturentwurf (Supervisor, Event Queue, 11 Manager) bewerten, Grundgerüst anlegen | Kritik: Kfz-Rot 4 s statt 5 s, fester Kfz-Kreislauf, Grundzustand fehlt, Queue und `.cpp`-Manager zu aufwendig. Gerüst mit Stubs, kompiliert | Vereinfachung gewählt (E9), deutsche Namen (E10); Funktionsinhalte schreiben wir selbst |
| 15.12.2026 | Lennart | README kürzen, roten Faden und Supervisor-Diagramm | README mit Idee → Supervisor → Code → Stand; Details nach `docs/` | übernommen |
| 15.12.2026 | Lennart | ganzes Repo auf Fehler und Doppelungen prüfen | Widersprüche bei Bahn/RTW/Nacht aufgelöst (Vorschläge E11–E13), Dokumente zusammengelegt, Testprotokoll und automatische Kompilierprüfung ergänzt | E11–E13 noch zu bestätigen |
| 21.12.2026 | TODO: Name | M1 erklären und den Code dazu schreiben | `ausgaben.h`: Pins einrichten, Kfz-Ampeln aus dem Sollbild schalten; Lampentest für die Verdrahtung | TODO: nach dem Test in Velxio eintragen |
| 28.12.2026 | Ole | Schaltung in Velxio aufbauen (M1) | `velxio/ArduinoMergan.vlx` und `velxio/Lampentest.vlx` per Skript erzeugt: Anordnung nach Abbildung 1, Pins nach hardware.md; im Simulator automatisch getestet (alle LEDs, alle Taster, T1b) | TODO: nach eigener Prüfung eintragen |
| 28.12.2026 | Ole | Code für M2 bis M4 möglichst einfach schreiben | Taster, Grundzustand, Fußgängerzyklus (Variante A), LCD-Countdown, Buzzer | TODO: nach eigenem Test eintragen, was geändert wurde |
| 28.12.2026 | Ole | Code von M1 bis M4 noch einmal prüfen | kompiliert ohne Warnungen im eigenen Code; Hinweise: kein Countdown bei Tastendruck in Schritt 4–5 (A2.9), LCD-Schreiben kann den Buzzer-Ton verkürzen, `modusWechseln()` in `setup()` wirkungslos; am Code nichts geändert | TODO: eintragen, was ihr davon übernehmt |
| 29.12.2026 | Lennart | Repo-Stand M1 bis M4 prüfen, wo nötig vereinfachen, nächste Schritte | Countdown auch bei Tastendruck in Schritt 4 und 5 (A2.9), wirkungslose Zeile in `setup()` entfernt, Frist und Stand in der README; T2 bis T6 und T8 in Velxio automatisch gemessen, alle Zeiten passen (T7 Ton nicht geprüft) | TODO: nach eigenem Test (T8) eintragen |
| 29.12.2026 | Lennart | M5 bis M9 fertigstellen, danach gemeinsam anpassen | gesamter Code für Pfeile, Sicherheitsprüfung, Nacht, RTW, Busampel, Bahnübergang; Auslegungen E14 bis E21; geprüft mit Dauersimulation und unabhängigen Prüf-Agenten, gefundene Fehler behoben | TODO: Block für Block durchgehen, eigene Änderungen eintragen |
| 30.12.2026 | Lennart | Repo auf das Minimum kürzen: ein Diagramm, Ordnerstruktur, Zuordnung Code zu Diagramm | README neu, Doku von 10 auf 4 Dateien, Blocknummern in `loop()` und in den Dateiköpfen; am Verhalten nichts geändert | TODO: nach eigener Prüfung eintragen |
