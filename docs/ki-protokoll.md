# KI-Protokoll

Wir nutzen KI (Claude) als Werkzeug. Hier steht, wofür, was wir übernommen haben und was wir geändert oder verworfen haben.

| Datum | Wer | Anfrage an die KI | Ergebnis der KI | Übernommen / geändert / verworfen | Begründung |
|---|---|---|---|---|---|
| 08.12.2026 | Lennart | README aus der kopierten Aufgabenstellung übersichtlich aufbereiten; Projekt mit Diagrammen strukturieren | Neue README mit Anforderungs-IDs, Festlegungen F1–F6, offene Fragen; `docs/` mit Pinbelegung, Zustandsdiagrammen, Zeitablauf (2 Varianten), Konfliktmatrix-Vorlage | übernommen als **Entwurf**; Festlegungen stehen als „Vorschlag“ im Entscheidungslog | Muss vom Team geprüft und bestätigt werden; Konfliktmatrix füllen wir selbst |
| 15.12.2026 | Lennart | Eigenen Architekturentwurf (Supervisor, Event Queue, 11 Manager) bewerten lassen; Grundgerüst im Repo anlegen | Bewertung: Prioritäten und Failsafe gut; Fehler (Kfz-Rot 4 s statt 5 s, fester Kfz-Kreislauf, fehlender Grundzustand); Queue und `.cpp`-Manager zu aufwendig. Gerüst mit 15 Dateien, nur Stubs mit `TODO`, kompiliert | Vereinfachung (E9) übernommen, deutsche Namen gewählt (E10); Funktionsinhalte schreiben wir selbst | Code soll blockweise von uns erklärt werden können |

## Vorlage für neue Einträge

```markdown
| TT.MM.JJJJ | Name | Was wurde gefragt? | Was kam heraus? | übernommen / geändert / verworfen | Warum? |
```
