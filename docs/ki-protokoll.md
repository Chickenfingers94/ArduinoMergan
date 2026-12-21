# KI-Protokoll

Wir nutzen KI (Claude) als Werkzeug. Hier steht, wofür, und was wir übernommen, geändert oder verworfen haben. Neue Einträge unten anhängen.

| Datum | Wer | Anfrage | Ergebnis der KI | Was wir daraus gemacht haben |
|---|---|---|---|---|
| 08.12.2026 | Lennart | kopierte Aufgabenstellung aufbereiten, Projekt mit Diagrammen planen | README mit Anforderungs-IDs; Pinbelegung, Zustandsdiagramme, Zeitablauf (2 Varianten), Vorlage Konfliktmatrix | als Entwurf übernommen; Auslegungen stehen als Vorschläge E1–E6 in [entscheidungen.md](entscheidungen.md); Konfliktmatrix füllen wir selbst |
| 15.12.2026 | Lennart | eigenen Architekturentwurf (Supervisor, Event Queue, 11 Manager) bewerten, Grundgerüst anlegen | Kritik: Kfz-Rot 4 s statt 5 s, fester Kfz-Kreislauf, Grundzustand fehlt, Queue und `.cpp`-Manager zu aufwendig. Gerüst mit Stubs, kompiliert | Vereinfachung gewählt (E9), deutsche Namen (E10); Funktionsinhalte schreiben wir selbst |
| 15.12.2026 | Lennart | README kürzen, roten Faden und Supervisor-Diagramm | README mit Idee → Supervisor → Code → Stand; Details nach `docs/` | übernommen |
| 15.12.2026 | Lennart | ganzes Repo auf Fehler und Doppelungen prüfen | Widersprüche bei Bahn/RTW/Nacht aufgelöst (Vorschläge E11–E13), Dokumente zusammengelegt, Testprotokoll und automatische Kompilierprüfung ergänzt | E11–E13 noch zu bestätigen |
| 21.12.2026 | TODO: Name | M1 erklären und den Code dazu schreiben | `ausgaben.h`: Pins einrichten, Kfz-Ampeln aus dem Sollbild schalten; Lampentest für die Verdrahtung | TODO: nach dem Test in Velxio eintragen |
