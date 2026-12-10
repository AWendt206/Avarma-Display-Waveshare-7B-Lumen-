# Changelog

## v2.0.0 – 2026-12-10 – „Lumen“
Neue Oberfläche. Die klassische Oberfläche bleibt als Release v1.0.1 verfügbar.
- **Vier Einstiege** statt Kachelnavigation: Übersicht · Anlage · Bedienen · Menü; alle bisherigen Fachseiten über das Menü.
- **Übersicht:** Heiz-Sollwert groß im Metallring, Vor-/Rücklauf, Leistung, Frequenz, Tagesleiste (Starts, Abtauungen, Laufzeit).
- **Zustandslogik** `lumen_state.h`: erst Datenquelle, dann Störung, Abtauung, Betrieb. Bei veralteten Daten keine Behauptung
  über die Anlage, Lichtbogen aus. Farbe immer mit Text.
- **Abtauung:** eisblauer Bogen und Frost-Ebene auf dem Ring – nur bei bestätigter Abtauung mit frischen Daten.
- **Anlage & Speicher:** Wärmepumpe und zwei 500-l-Speicher mit je zwei Messpunkten (vorbereitet für NTC-Fühler).
- **Bedienen:** Entwurf → Bestätigung → Senden → „übernommen“ erst nach Rückmeldung aus Home Assistant (Zeitlimit 15 s);
  bei Störung nur „AUS“ möglich; Sollwert-Prüfung 25–45 °C.
- Schrift Open Sans; Grafiken als WebP in SVG (klein, ca. 2,75 MB Firmware = 70 % der OTA-Partition).
- **HA-Paket:** `sensor.avarma_gateway_datenalter` nutzt jetzt den Gateway-Herzschlag (uptime), falls vorhanden –
  behebt falsches „Daten veraltet“, weil HA nur Wertänderungen meldet. Rückfall auf die Außentemperatur.
- Neue Dokumente: `docs/KI-BRIEFING-MCP.md` (Briefing für KI-Assistenten), `docs/gateway-herzschlag.md`.
- Umstieg: Ordner `avarma_display/` komplett ersetzen, `seiten_lumen` in `packages:` ergänzen (siehe README).

## v1.0.1 – 2026-12-03
- Fix: `esp32: watchdog_timeout: 30s` und `loop_task_stack_size: 16384`. Der LVGL-Aufbau dauerte länger als der 5-s-Watchdog; das Gerät stürzte nach OTA-Updates ab und fiel unbemerkt auf die alte Firmware zurück.

## v1.0.0 – 2026-12-03
Erste öffentliche Version.
- 11 Seiten: Übersicht, Hydraulik, Kältekreis, Füllmengen-Indizien, Analyse, Energie, Haus & Wetter,
  Statistik & Heizsaison, Bedienung, System, Menü
- Heizsaison automatisch erkannt (≥ 3 kWh/Tag), Vorsaison-Vergleich
- 5-Tage-Stromprognose aus Wettervorhersage und eigener Verbrauchshistorie
- Einstellbare Nachtschaltung (Beginn/Ende/Helligkeit), Auto-Dimmen, Rückkehr zur Übersicht, Berührung weckt
- Bedienung nur mit Bestätigungsdialog (Betrieb, Vorlauf-Soll 25–45 °C, Nachtmodus)
- Home-Assistant-Paket mit Helfern und 4 Automationen
- Optional: Adapter für Panasonic Aquarea mit HeishaMon
- Anleitungen: Einsteiger, KI-Assistent (MCP), Aquarea/HeishaMon, Trennpuffer mit Warmwasser
