# Display mit KI-Assistent (MCP) einbinden und verändern

Copyright (c) 2026 AWendt206 – https://github.com/AWendt206/

Dieses Display ist komplett mit einem KI-Assistenten (Claude) entstanden, der über **MCP-Server** direkt auf
Home Assistant und ESPHome zugreift. Hier steht, wie du das selbst einrichtest, welche Regeln der Assistent
einhalten muss und mit welchen Aufträgen du das Display anpasst.

> [!TIP]
> **Kurzweg:** Gib deinem Assistenten die Datei **[KI-BRIEFING-MCP.md](KI-BRIEFING-MCP.md)**. Sie enthält alle Regeln,
> den Aufbau von Lumen, die benötigten Entitäten und die Prüfschritte – der Assistent kann dann direkt loslegen.

> [!IMPORTANT]
> Der Assistent arbeitet in **deinem** System. Lies jede Freigabe-Abfrage, bevor du zustimmst,
> und mach vorher ein Backup. Flashen per USB und Arbeiten an der Hardware übernimmt kein Assistent.

---

## 1. Was ist MCP – in einem Satz

Das **Model Context Protocol** verbindet einen KI-Assistenten mit Werkzeugen. Hier sind das zwei Server:

| MCP-Server | Wofür | Typische Werkzeuge |
|---|---|---|
| **Home Assistant** (z. B. *ha-mcp*) | Helfer, Automationen und Templates anlegen, Zustände und Historie lesen, Apps steuern | `ha_config_set_automation`, `ha_config_set_helper`, `ha_eval_template`, `ha_get_history`, `ha_manage_app` |
| **ESPHome Device Builder** (ab 2026.10 eingebaut, Endpunkt `/api/mcp`) | Konfiguration prüfen, kompilieren, per WLAN installieren | `validate_config`, `compile`, `install`, `get_job` |

Der ESPHome-MCP lässt sich auch **über** den Home-Assistant-MCP erreichen (App-Proxy `ha_manage_app`).
Dann brauchst du nur einen MCP-Server im Assistenten.

---

## 2. Einrichtung

1. **Home-Assistant-MCP-Server** installieren, entweder als App (Add-on) in Home Assistant oder lokal.
   Er braucht Konfigurationsrechte (Helfer, Automationen, Apps). Ein reiner Sprachsteuerungs-MCP genügt nicht.
2. Im Assistenten (z. B. Claude Desktop oder Claude Code) den Server eintragen und verbinden.
3. Prüfen, ob es funktioniert: Frag „Welche ESPHome-Geräte habe ich?“ Der Assistent sollte `avarma-display` finden.
4. Für Datei-Uploads in `/config/esphome/` braucht der Assistent Dateizugriff. Zwei Wege:
   - **File editor (App `core_configurator`)** über den App-Proxy:
     - `POST /api/save`, Body `filename=/homeassistant/esphome/…&text=…` (form-urlencoded).
     - Dabei nur `%` → `%25`, `&` → `%26` und `+` → `%2B` maskieren.
     - Prüfen mit `GET /api/file?filename=…`.
   - Oder das ESPHome-Werkzeug `update_config`. Es braucht den kompletten alten Text als `expected` und ist bei großen Dateien unhandlich.

---

## 3. Harte Regeln für den Assistenten (bitte mitgeben)

Kopiere diesen Block an den Anfang jeder Unterhaltung:

```text
Regeln für avarma-display:
1. Ändere NIEMALS Reglerparameter der Wärmepumpe (P-Parameter, Heizkurve, Frostschutz usw.).
2. Das Display darf nur schreiben: Betrieb EIN/AUS, Vorlauf-Soll 25–45 °C, Nachtmodus EIN/AUS + Start/Ende –
   und nur nach Bestätigungsdialog auf dem Display. Füge keine weiteren Schreibaktionen hinzu.
3. Automationen und Helfer für das Display dürfen nur lesen und input_text/input_number/input_datetime beschreiben.
4. Keine Passwörter, API-Schlüssel, IP-Adressen oder Tokens in Antworten, Dateien oder Commits.
5. Vor jeder Installation: validate_config. Nach der Installation: Job-Status prüfen UND in Home Assistant die
   Firmware-Version (sw_version) des Displays – sie muss die neue Build-Zeit zeigen. "OTA successful" allein genügt nicht.
6. Behaupte nichts als installiert oder getestet, was du nicht nachgeprüft hast.
7. Kältekreis (R290): nie zum Selbst-Nachfüllen raten – nur Fachbetrieb.
```

---

## 4. Wie das Display aufgebaut ist (für den Assistenten)

| Datei | Inhalt | Typische Änderungen |
|---|---|---|
| `avarma-display.yaml` | Substitutions (Räume), WLAN/API, Hardware, Watchdog, Liste der Packages | Raumsensoren, Gerätename |
| `01_basis.yaml` | `includes` (lumen_state.h), `globals`, Schriften (Open Sans, MDI), Bilder, Zeit, Intervalle | neue Glyphen, neue Globals, neue Bilder |
| `02_skripte.yaml` | `status_update`, `ring_anim`, `nav_set`, `hdr_update`, `do_action`/`fb_check`, `idle_check`, `wake`, `stats_update`, `trend_update`, `saison_update`, `prog_update` … | Logik, Texte, Farben je Zustand |
| `03_sensoren.yaml` | alle `homeassistant`-Sensoren und ihre `on_value`-Aktionen | **andere Entitäten zuordnen** |
| `04_oberflaeche.yaml` | Stile, `top_layer` (Kopfzeile, Navigation, Dialog, Weck-Ebene), Seiten 0–2 | Übersicht (Ring), Hydraulik, Kältekreis |
| `05_seiten.yaml` | Seiten 3–6 | Analyse, Energie, Haus & Wetter, Bedienen |
| `06_seiten_lumen.yaml` | Seiten 7–11 | System, Menü, Statistik, Füllmengen-Indizien, Anlage |
| `lumen_state.h` | Zustandslogik: Quelle → Störung → Abtauung → Betrieb; Farben; Sollwert-Prüfung 25–45 °C | nur mit Bedacht ändern |

Wichtige Eigenheiten (LVGL 9 in ESPHome):
- In Lambdas ist `id(widget)` ein `lv_obj_t*`. Nur **Linien** brauchen `id(linie)->obj`.
- Seitenwechsel immer zusammen mit `script.execute: {id: nav_set, n: <Seite>}`, damit Navigation, Untertitel und `cur_page` stimmen.
- Schriften (Open Sans) enthalten nur die definierten Glyphen. Ein fehlendes Zeichen (z. B. „≈“, „→“) erscheint nicht; für Pfeile „»“ verwenden. Entweder in `glyphs:` ergänzen oder ein anderes Zeichen nehmen.
- Zahlen formatiert die Funktion `id(fmt)(wert, nachkommastellen, "Präfix", "Einheit")` mit deutschem Komma.
- Datenübergabe aus Home Assistant für komplexe Werte erfolgt als **Text** in `input_text` (z. B. `MM:strom:waerme;…`). Die Skripte zerlegen diesen Text.

---

## 5. Beispiel-Aufträge

**Neue Entität anzeigen**
```text
Zeige auf der Seite "Energie" in der Tagesbilanz statt "Abtauungen" den Wert sensor.mein_pv_ueberschuss in kW
mit einer Nachkommastelle. Ändere 03_sensoren.yaml und 05_seiten.yaml, validiere, installiere per OTA
und prüfe den Job.
```

**Raum austauschen**
```text
Ersetze in avarma-display.yaml Raum 4 durch "Kinderzimmer" mit sensor.kinderzimmer_temperatur.
Validieren und installieren.
```

**Andere Wärmepumpe**
```text
Ich habe eine Panasonic Aquarea mit HeishaMon. Lege nach docs/panasonic-aquarea-heishamon.md die
Adapter-Sensoren in Home Assistant an. Zeig mir vorher die Zuordnungstabelle zur Kontrolle.
```

**Speicherfühler auf der Anlagen-Seite anzeigen (Lumen)**
```text
Ich habe jetzt Fühler an den beiden 500-l-Speichern: sensor.speicher1_oben, sensor.speicher1_unten,
sensor.speicher2_oben, sensor.speicher2_unten. Binde sie auf der Seite "Anlage" (page_11 in 06_seiten_lumen.yaml)
an die Felder NTC 1–4 an, mit einer Nachkommastelle und "—" bei fehlendem Wert. Halte dich an KI-BRIEFING-MCP.md,
validiere, installiere und prüfe die Build-Zeit.
```

**Layout ändern**
```text
Baue die Hydraulik-Seite nach docs/trennpuffer-warmwasser.md auf Trennpuffer + Warmwasserspeicher um.
Ich habe die Fühler sensor.trennpuffer_oben, sensor.trennpuffer_unten, sensor.ww_speicher_oben, sensor.ww_speicher_unten.
```

---

## 6. Typischer Ablauf einer Änderung

1. Assistent liest die betroffene Datei (`GET /api/file?filename=…`).
2. Er ändert lokal und lädt die Datei wieder hoch (`/api/save`). Danach vergleicht er die Länge.
3. ESPHome-MCP: `validate_config` → bei „Configuration is valid“ weiter.
4. `install` → liefert `job_id` und `upload_job_id`.
5. `get_job` auf beide Jobs, bis „OTA successful“ erscheint.
6. In Home Assistant die **Firmware-Version des Displays** prüfen (`ha_get_device` → `sw_version`): Sie muss die
   Build-Zeit aus dem Compile-Log zeigen. Bleibt die alte Zeit, ist die neue Firmware beim Start abgestürzt und
   der ESP32 auf die alte zurückgefallen (OTA-Rollback).

Fehlermeldungen beim Kompilieren gibt der Assistent über `get_job` aus. Häufige Ursachen:
- doppelte `id`
- fehlende Glyphe
- `lv_obj_t*` statt `->obj` bei Linien

---

## 7. Was du dem Assistenten NICHT gibst

- `secrets.yaml`, WLAN-Passwort, API-Schlüssel
- Freigaben für Aktionen an der Wärmepumpe „zum Testen“

[☕ Projekt unterstützen (PayPal)](https://www.paypal.me/git324)
