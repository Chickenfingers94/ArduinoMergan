# Entscheidungslog

Jede Entscheidung, die nicht direkt aus der Aufgabenstellung folgt, steht hier. Neue Einträge unten anhängen.

**Status:** *Vorschlag* = noch nicht vom Team bestätigt · *Entschieden* = vom Team bestätigt · *Geändert* = später revidiert (alte Fassung bleibt stehen).

---

### E1 – Grundzustand

- **Frage:** Welche Richtung ist im Grundzustand Grün?
- **Optionen:** West-Ost oder Nord-Süd.
- **Entscheidung:** West-Ost Grün, Überwege N/S Grün.
- **Begründung:** Abbildung 1 zeigt diesen Zustand; B2 Schritt 1 beginnt mit „Ost-West wechselt auf Rot“.
- **Herkunft:** Vorschlag KI, abgeleitet aus Abbildung 1
- **Status:** Vorschlag

### E2 – Getrennte Pins für Nord und Süd

- **Frage:** Dürfen gegenüberliegende Ampeln parallel an denselben Pins hängen?
- **Optionen:** parallel (spart 6 Pins) oder getrennt.
- **Entscheidung:** getrennt.
- **Begründung:** RTW (A5.2) und Bahnübergang (B2 Schritt 1–2) schalten nur eine Zufahrt Grün.
- **Herkunft:** Vorschlag KI
- **Status:** Vorschlag

### E3 – Fußgängergruppen

- **Frage:** Wie viele Fußgängerampeln werden getrennt angesteuert?
- **Entscheidung:** zwei Gruppen (N/S, W/O), je 4 Ampeln parallel.
- **Begründung:** passt zu LCD-Zeilen und Buzzer-Pins aus der Aufgabe.
- **Herkunft:** Vorschlag KI
- **Status:** Vorschlag

### E4 – Prioritäten

- **Entscheidung:** Bahnübergang > RTW > Nacht > Fußgängeranforderung; Anforderungen werden gespeichert.
- **Begründung:** B2.7, A5.3, A6.1.
- **Herkunft:** Vorschlag KI
- **Status:** Vorschlag

### E5 – „3 Sekunden bis zum Straßenseitenwechsel“

- **Frage:** Was bedeuten die 3 s?
- **Optionen:** (a) Wartezeit nach Tastendruck bis Gelb, (b) Räumzeit der Fußgänger, (c) Abstand der Abbiegepfeile.
- **Entscheidung:** (a).
- **Begründung:** 3 + 2 + 1 = 6 s passt zum LCD-Beispiel `Gruen in 6s`.
- **Herkunft:** Vorschlag KI – Rechnung bitte selbst nachprüfen
- **Status:** Vorschlag, Lehrkraft fragen

### E6 – Programmstruktur

- **Entscheidung:** Zustandsautomat mit `millis()`, Phasen als Tabelle, kein `delay()`.
- **Begründung:** Mehrere Dinge laufen gleichzeitig (Taster, LCD, Buzzer, Bahn).
- **Herkunft:** Vorschlag KI
- **Status:** Vorschlag

### E7 – Umfang

- **Entscheidung:** Pflicht + B1 + B2; dadurch entfällt die Dokumentation.
- **Herkunft:** Team (Lennart), 08.12.2026
- **Status:** Entschieden

### E8 – Fußgängerzyklus Variante A oder B

- **Frage:** Wird nur West-Ost unterbrochen (A) oder wechselt die Kreuzung auf Nord-Süd (B)?
- **Details:** [zeitablauf.md](zeitablauf.md)
- **Status:** offen

### E9 – Architektur

- **Frage:** Wie wird der Code aufgeteilt?
- **Optionen:** (a) Lennarts Entwurf: Supervisor, Event Queue, 11 `.cpp`-Manager; (b) Module als `.h`-Dateien, alle in einer `.ino`, Merk-Variablen statt Queue; (c) alles in einer `.ino`.
- **Entscheidung:** (b).
- **Begründung:** Supervisor, Prioritäten, Sicherheitsprüfung und Failsafe aus dem eigenen Entwurf bleiben erhalten. Wegfallen: Event Queue, Klassen und `extern`-Deklarationen, die viel zu erklären wären, aber nichts mit Ampeln zu tun haben. Details: [architektur.md](architektur.md).
- **Herkunft:** Entwurf Lennart, Vereinfachung von der KI vorgeschlagen, vom Team gewählt (15.12.2026)
- **Status:** Entschieden

### E10 – Sprache im Code

- **Entscheidung:** deutsche Bezeichner (`fussgaengerAblauf()`, `kfz.h`).
- **Begründung:** passt zur Aufgabe und zur Erklärung im Unterricht.
- **Herkunft:** Team, 15.12.2026
- **Status:** Entschieden
