# KI-Briefing: avarma-display „Lumen“ mit MCP installieren und ändern

> **Für Menschen:** Gib diese ganze Datei deinem KI-Assistenten (z. B. Claude) zu Beginn der Unterhaltung –
> als Anhang oder per Copy & Paste. Der Assistent braucht Zugriff auf einen **Home-Assistant-MCP-Server**
> (z. B. *ha-mcp*) mit Konfigurationsrechten. Einrichtung: [anleitung-ki-mcp.md](anleitung-ki-mcp.md).
> Mach vorher ein Backup und lies jede Freigabe-Abfrage, bevor du zustimmst.

Copyright (c) 2026 AWendt206 – https://github.com/AWendt206/ · MIT-Lizenz

---

## 0. Auftrag an dich, den Assistenten

Du hilfst beim Installieren oder Ändern von **avarma-display v2 („Lumen“)**: einer ESPHome/LVGL-Oberfläche für das
Waveshare ESP32-S3-Touch-LCD-7B (1024 × 600), die Werte einer Avarma-12-kW-Wärmepumpe (R290) aus Home Assistant zeigt.
Arbeite schrittweise, prüfe jeden Schritt nach und melde Ergebnisse ehrlich – auch Fehlschläge.

## 1. Harte Regeln (nicht verhandelbar)

1. **Niemals Reglerparameter der Wärmepumpe ändern** (P-Parameter, Heizkurve, Hysterese, Frequenzen, Frostschutz …) –
   weder direkt noch über neue Schaltflächen, Automationen oder Skripte. Auch nicht „zum Testen“.
2. Das Display darf **nur** schreiben: `select.hausinstallation_avarma_betrieb` (EIN/AUS),
   `number.hausinstallation_avarma_vorlauf_sollwert_heizen` (**25–45 °C**), `select.hausinstallation_avarma_nachtmodus`
   sowie `number.hausinstallation_avarma_nachtmodus_start/_ende` – und nur nach dem Bestätigungsdialog auf dem Display.
   Füge **keine** weiteren Schreibaktionen hinzu und entferne keine Bereichsprüfung.
3. Helfer und Automationen des Display-Pakets dürfen nur lesen und `input_text` / `input_number` / `input_datetime` beschreiben.
4. **Keine Geheimnisse ausgeben oder speichern:** WLAN-Passwort, API-Schlüssel, OTA-/AP-Passwort, Tokens, IP-Adressen –
   nicht in Antworten, Dateien, Logs oder Commits. `secrets.yaml` nur lesen, wenn der Mensch es ausdrücklich verlangt.
5. **Nichts als erledigt melden, was du nicht nachgeprüft hast.** „OTA successful“ ist **kein** Beweis (siehe 6.3).
6. **Kältekreis (R290, brennbar):** nie zum Selbst-Nachfüllen oder Öffnen raten – nur zertifizierter Fachbetrieb.
   Die „Füllmengen-Indizien“ sind Hinweise, keine Diagnose.
7. Vor riskanten oder schwer umkehrbaren Schritten (Löschen, Überschreiben fremder Dateien, Neustart von Home Assistant,
   Flashen) kurz ankündigen und auf Zustimmung warten. Vorher eine Sicherungskopie der betroffenen Datei anlegen.
8. Keine Commits/Pushes in Git-Repositories ohne ausdrücklichen Auftrag.

## 2. Werkzeuge

| Weg | Wofür | Hinweise |
|---|---|---|
| **Home-Assistant-MCP** | Zustände/Historie lesen, Templates testen (`ha_eval_template`), Helfer/Automationen, Geräte-Infos (`ha_get_device`) | Vor dem Anlegen von Helfern die Best-Practice-Hinweise des Servers lesen, falls er welche anbietet. |
| **ESPHome-MCP** (Device Builder ab 2026.10, Endpunkt `/api/mcp`) | `list_devices`, `get_config`, `validate_config`, `compile`, `install`, `get_job` | Über den HA-MCP erreichbar: App-Proxy (`ha_manage_app`, Slug der ESPHome-App, `path: /api/mcp`, JSON-RPC `tools/call`). |
| **File editor** (App `core_configurator`) | Dateien in `/homeassistant/esphome/` lesen/schreiben | Über den App-Proxy: `GET /api/file?filename=…`, `POST /api/save` mit form-urlencoded `filename=…&text=…`. Bei manueller Kodierung mindestens `%`→`%25`, `&`→`%26`, `+`→`%2B`. **Nach jedem Speichern zurücklesen und vergleichen.** |

`update_config` des ESPHome-MCP verlangt den kompletten alten Dateitext als `expected` – für die großen Lumen-Dateien
(bis ~42 KB) ist der File editor der praktischere Weg.

## 3. Aufbau

```
/homeassistant/esphome/
├── avarma-display.yaml          ← Hauptdatei: substitutions (Name, Räume), WLAN/API/OTA, Hardware, packages
├── secrets.yaml                 ← NICHT anfassen/ausgeben
└── avarma_display/
    ├── 01_basis.yaml            ← esphome.includes (lumen_state.h), globals, Schriften (Open Sans via gfonts + MDI), Bilder, Zeit, Intervalle
    ├── 02_skripte.yaml          ← alle Skripte (s. u.)
    ├── 03_sensoren.yaml         ← homeassistant-Sensoren + on_value → Skripte
    ├── 04_oberflaeche.yaml      ← Stile, top_layer (Kopfzeile, Navigation, Dialog, Weck-Ebene), page_0–2
    ├── 05_seiten.yaml           ← page_3–6
    ├── 06_seiten_lumen.yaml     ← page_7–11
    ├── lumen_state.h            ← Zustandslogik (C++)
    └── *.svg                    ← Grafiken (WebP in SVG-Hülle, ESPHome rastert mit resvg)
/homeassistant/packages/avarma_display.yaml   ← Helfer, Datenalter-Template, 4 Automationen
```

**Seiten:** `page_0` Übersicht (Metallring) · `page_1` Hydraulik · `page_2` Kältekreis · `page_3` Analyse ·
`page_4` Energie · `page_5` Haus & Wetter · `page_6` Bedienen · `page_7` System · `page_8` Menü ·
`page_9` Statistik & Heizsaison · `page_10` Füllmengen-Indizien · `page_11` Anlage & Speicher.
Navigation unten: Übersicht (0) · Anlage (11) · Bedienen (6) · Menü (8).

**Wichtige Skripte:** `status_update` (Zustand → Kopfzeile, Ringtext, Bogenfarbe, Frost-Ebene `ov_frost`),
`ring_anim` (Bogen dreht nur bei laufendem Verdichter, sichtbarer Seite, nicht gedimmt), `hdr_update` (Datenalter),
`nav_set` (Navigation/Untertitel/`cur_page`), `fb_check`/`fb_set`/`do_action` (Bedienen: Entwurf → Dialog → Senden →
Rückmeldung von HA, Zeitlimit 15 s), `idle_check`/`wake` (Rückkehr zur Übersicht, Dimmen, Nachtschaltung),
`stats_update`, `trend_update`, `saison_update`, `prog_update`.

**Zustandslogik (`lumen_state.h`, Reihenfolge fest):**
1. Quelle nicht frisch (Datenalter > 300 s, Gateway offline) **oder** Flags unbekannt → `UNKNOWN` („Daten veraltet/fehlen“, Bogen aus).
2. Störung/Alarm → `FAULT` (bernstein). 3. Abtauung → `DEFROST` (eisblau + Frost). 4. Betrieb AUS → `OFF`.
5. Verdichter läuft → `RUNNING`, sonst `IDLE`.
Unbekannte Werte nie als „AUS“ deuten. Farbe nie als einziges Signal – immer Text dazu.

## 4. Benötigte Home-Assistant-Entitäten

Vor der Installation mit `ha_eval_template` prüfen, welche fehlen (fehlende zeigen „--“, das Display stürzt nicht ab).

- **Gateway (avarma-ha, ESPHome):** `sensor.hausinstallation_avarma_` + `aussentemperatur`, `vorlauftemperatur`,
  `rucklauftemperatur`, `verdichterfrequenz_ist`, `verdichterstrom`, `hochdruck`, `niederdruck`, `heissgastemperatur`,
  `sauggastemperatur`, `flussigtemperatur_kaltemittel`, `kondensationstemperatur`, `verdampfungstemperatur`,
  `lamellentemperatur`, `expansionsventil_schritte`, `lufter_1_drehzahl`, `wasserdurchfluss`, `spreizung_anlage`;
  `binary_sensor.hausinstallation_avarma_status`; schreibbar: siehe Regel 2.
- **Auswertungen (avarma-ha):** `binary_sensor.avarma_` + `abtauung`, `alarm`, `fehler_aktiv`, `verdichter_lauft`;
  `sensor.avarma_` + `modus`, `aktive_fehler`, `abtauungen_heute`, `verdichterstarts_heute`, `laufzeit_heute`,
  `o_laufzeit_pro_start`, `temperaturhub`, `uberhitzung`, `unterkuhlung`, `kondensation_vorlauf`, `luft_verdampfung`,
  `status_*` (5 Ampelwerte + `status_spreizung`), `arbeitszahl_tag/_monat_schatzung/_jahr_schatzung`,
  `warmemenge_tag/_monat/_jahr`, `strom_leistung/_tag/_monat` (Adapter auf die eigene Strommessung).
- **Display-Paket:** `sensor.avarma_gateway_datenalter`, `input_text.display_wetter_tag_1..5`, `display_statistik_monate`,
  `display_kaltekreis_trend`, `display_heizsaison`, `display_stromprognose`, `input_number.avarma_letzte_aufheizzeit`,
  `input_datetime.avarma_aufheizzyklus_start`.
- **Sonstiges:** `weather.forecast_home` (Met.no), bis zu 5 Raumsensoren über `substitutions` (`raumN_sensor`/`raumN_name`).

Andere Entitätsnamen? **Nicht** im Display-YAML suchen-und-ersetzen, sondern in Home Assistant Adapter-Template-Sensoren
mit den erwarteten IDs anlegen (Beispiel: `homeassistant/optional/heishamon_adapter.yaml`).

## 5. Ablauf: Erstinstallation

1. Mensch fragen: Backup vorhanden? Gerätename? Raumsensoren (bis 5)? Ist avarma-ha installiert?
2. Entitäten prüfen (Abschnitt 4), Ergebnis als Tabelle zeigen: vorhanden / fehlt.
3. HA-Paket nach `/homeassistant/packages/avarma_display.yaml` schreiben, zurücklesen; prüfen, dass Packages in
   `configuration.yaml` aktiv sind; Neustart **ankündigen und bestätigen lassen**.
4. Optional, empfohlen: Gateway-Herzschlag (uptime-Sensor im Gateway) – siehe [gateway-herzschlag.md](gateway-herzschlag.md).
   Das ist eine Änderung am Gateway-Gerät: vorher zeigen, nur den `sensor: - platform: uptime`-Block ergänzen.
5. Display-Dateien nach `/homeassistant/esphome/` schreiben (Hauptdatei + Ordner `avarma_display/` mit **allen** Dateien,
   auch `lumen_state.h` und SVGs), jeweils zurücklesen und vergleichen.
6. `secrets.yaml`: dem Menschen sagen, welche Schlüssel fehlen (`display_api_key`, `display_ota_password`,
   `display_ap_password`, `wifi_ssid`, `wifi_password`) – **Werte trägt der Mensch selbst ein**.
7. `validate_config` → muss „Configuration is valid“ melden.
8. **Erstes Flashen per USB macht der Mensch** (ESPHome Builder → Install → Plug into this computer).
   Danach Gerät in HA hinzufügen und die Option „Gerät darf Home-Assistant-Aktionen ausführen“ aktivieren lassen.
9. Nachprüfen nach 6.3.

## 6. Ablauf: Änderung (OTA)

1. Betroffene Datei lesen; Kopie als Sicherung behalten.
2. Minimal ändern. Nur Dateien hochladen, die sich wirklich geändert haben; zurücklesen und vergleichen.
3. **Verifizieren:**
   1. `validate_config` → valid.
   2. `install` → liefert `job_id` (Kompilieren) und `upload_job_id`; beide mit `get_job` verfolgen, bis `completed`.
      Bei Fehlern die letzten Zeilen der Ausgabe zeigen. Flash-Belegung aus der Ausgabe nennen (aktuell ~70 %).
   3. **Build-Zeit prüfen:** `ha_get_device` des Displays → `sw_version` muss die neue `build_time_str` aus dem
      Compile-Log enthalten. Steht dort die alte Zeit, ist die neue Firmware beim Start abgestürzt und der ESP32 per
      OTA-Rollback auf die alte zurückgefallen – obwohl „OTA successful“ gemeldet wurde.
   4. Funktion prüfen: Werte da, Datenalter plausibel, betroffene Seite ansehen lassen.

## 7. Bekannte Fallstricke

| Thema | Regel |
|---|---|
| Watchdog / OTA-Rollback | `esp32: watchdog_timeout: 30s` und `framework.advanced.loop_task_stack_size: 16384` in der Hauptdatei **nie entfernen**: ~1500 LVGL-Widgets aus dem PSRAM brauchen länger als die Standard-5-s. |
| Glyphen | Schriften enthalten nur gelistete Zeichen. Open Sans hat kein „→“ – „»“ verwenden; „≈“ → „ca.“. Neue Sonderzeichen in `glyphs:` ergänzen. |
| LVGL 9 in Lambdas | `id(widget)` ist bereits `lv_obj_t*` (kein `->obj`, außer bei Linien). |
| IDs | IDs sind global über alle Packages – doppelte `id` bricht den Build. |
| Seitenwechsel | immer zusammen mit `script.execute: {id: nav_set, n: <Seite>}`. |
| Neue Seite | `page_N` in einer Seitendatei **und** `nav_set`/Menü-Kachel ergänzen; Seiten dürfen auf mehrere Packages verteilt sein. |
| Datenübergabe | komplexe Werte kommen als Text in `input_text` (z. B. `MM:strom:waerme;…`) und werden in Skripten zerlegt – Format nicht ändern, ohne die passende Automation anzupassen. |
| Datenalter | `sensor.avarma_gateway_datenalter` misst `last_reported`; HA meldet nur Wertänderungen → Herzschlag-Sensor nutzen. |
| Frost-Ebene | `ov_frost` nur in `status_update` bei `Phase::DEFROST` einblenden – nie bei veralteten Daten. |
| Grafiken | neue Bilder als SVG mit eingebettetem WebP (klein, `type: RGB565` + `transparency: alpha_channel`); große Uploads ggf. teilen. |
| Bedienen | Bereichsprüfungen und Bestätigung in `do_action` bleiben; bei Störung nur „AUS“ zulassen. |
| Internet beim Kompilieren | Open Sans (gfonts) und MDI-Icons werden beim ersten Build geladen. |

## 8. Antwortformat gegenüber dem Menschen

- Kurz, auf Deutsch, ohne Fachjargon, wo es nicht nötig ist.
- Was geändert wurde (Dateien, Zeilen), was geprüft wurde (Validierung, Build-Zeit), was offen ist.
- Fehlschläge mit Ursache nennen; nichts beschönigen.
- Keine Geheimnisse, keine privaten IP-Adressen.
