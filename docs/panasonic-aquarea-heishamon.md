# Umbau für Panasonic Aquarea mit HeishaMon

Copyright (c) 2026 AWendt206 – https://github.com/AWendt206/

Das Display wurde für die Avarma 12 kW gebaut, lässt sich aber auf eine **Panasonic Aquarea** übertragen,
die über **[HeishaMon](https://github.com/Egyras/HeishaMon)** per MQTT an Home Assistant angebunden ist.

**Grundidee:** Wir ändern das Display **nicht**. Stattdessen legt ein Adapter-Paket in Home Assistant Entitäten mit
genau den Namen an, die das Display erwartet (`sensor.hausinstallation_avarma_…`). Der Adapter liest dafür die
HeishaMon-MQTT-Topics direkt. Das funktioniert mit und ohne die HeishaMon-HACS-Integration.

> [!WARNING]
> - Die Kältekreis-**Ampel** und ihre Richtwerte stammen von einer Avarma mit **R290**. Aquarea-Geräte arbeiten je nach Serie mit R32, R410A oder R290 und haben andere Normalwerte. Die Ampel bleibt auf der Aquarea deshalb grau („nicht bewertbar“). Das ist Absicht.
> - Die schreibenden Entitäten im Adapter **schalten die Wärmepumpe** über HeishaMon-Befehle. Lies den Abschnitt [Bedienung](#bedienung-schreibende-befehle), bevor du sie aktiv lässt.

---

## Voraussetzungen

| Was | Prüfen |
|---|---|
| HeishaMon an der Aquarea, verbunden mit deinem MQTT-Broker | Im MQTT-Explorer erscheinen Topics wie `panasonic_heat_pump/main/Main_Outlet_Temp` |
| MQTT-Integration in Home Assistant | **Einstellungen → Geräte & Dienste → MQTT** ist eingerichtet |
| Basis-Topic `panasonic_heat_pump` | Anderes Topic in HeishaMon? Dann in `heishamon_adapter.yaml` per Suchen & Ersetzen anpassen |
| `avarma-ha` **nicht** installiert (zumindest nicht `avarma_basis.yaml`) | sonst gibt es doppelte Entitäts-IDs |

---

## Schritt für Schritt

1. **Adapter kopieren:** `homeassistant/optional/heishamon_adapter.yaml` nach `/config/packages/` kopieren.
2. **Display-Paket kopieren:** `homeassistant/packages/avarma_display.yaml` ebenfalls nach `/config/packages/`.
3. **Energie (empfohlen):** Aus [avarma-ha](https://github.com/AWendt206/) nur die Datei `avarma_energie.yaml` übernehmen. Sie braucht Vorlauf, Rücklauf, Durchfluss und den Verdichterstatus, und all das liefert der Adapter.
   - In dieser Datei die zwei Adapter-Zeilen auf deine Strommessung setzen.
   - Ohne eigenen Zähler nimmst du die interne Angabe der Aquarea: Leistung `sensor.heishamon_strom_leistung`, Energie `sensor.heishamon_strom_energie`.
   - Die interne Angabe ist nur grob, in Schritten von etwa 200 W. Ein eigener Zähler ist deutlich genauer.
4. **Konfiguration prüfen → Neu starten.**
5. **Kontrolle** unter Entwicklerwerkzeuge → Zustände:
   - `sensor.hausinstallation_avarma_vorlauftemperatur` zeigt eine Temperatur
   - `binary_sensor.avarma_verdichter_lauft` ist `on`, wenn der Verdichter läuft
   - `select.hausinstallation_avarma_betrieb` zeigt `EIN` oder `AUS`
6. **Display einrichten** wie in der [Einsteiger-Anleitung](anleitung-einsteiger.md) ab Schritt 5. Am ESPHome-Code änderst du nichts.

---

## Zuordnung: Display ↔ HeishaMon

Topic-Namen laut [HeishaMon MQTT-Topics](https://github.com/Egyras/HeishaMon/blob/master/MQTT-Topics.md).

| Display-Wert | Entität für das Display | HeishaMon-Topic | Bemerkung |
|---|---|---|---|
| Vorlauf | `sensor.hausinstallation_avarma_vorlauftemperatur` | `main/Main_Outlet_Temp` (TOP6) | ✔ |
| Rücklauf | `…_rucklauftemperatur` | `main/Main_Inlet_Temp` (TOP5) | ✔ |
| Außentemperatur | `…_aussentemperatur` | `main/Outside_Temp` (TOP14) | ✔ |
| Durchfluss | `…_wasserdurchfluss` | `main/Pump_Flow` (TOP1) | ✔ l/min |
| Verdichterfrequenz | `…_verdichterfrequenz_ist` | `main/Compressor_Freq` (TOP8) | ✔ |
| Verdichterstrom | `…_verdichterstrom` | `main/Compressor_Current` (TOP67) | ✔ |
| Lüfter | `…_lufter_1_drehzahl` | `main/Fan1_Motor_Speed` (TOP62) | ✔ |
| Heißgas | `…_heissgastemperatur` | `main/Discharge_Temp` (TOP50) | ✔ |
| Hochdruck | `…_hochdruck` | `main/High_Pressure` (TOP64) | Umrechnung kgf/cm² → bar (× 0,98) |
| Niederdruck | `…_niederdruck` | `main/Low_Pressure` (TOP66) | Umrechnung kgf/cm² → bar |
| Kondensation (Tk) | `…_kondensationstemperatur` | `main/Inside_Pipe_Temp` (TOP51) | **Näherung** (Rohrtemperatur innen) |
| Sauggas | `…_sauggastemperatur` | `main/Eva_Outlet_Temp` (TOP53) | **Näherung** |
| Lamelle | `…_lamellentemperatur` | `main/Outside_Pipe_Temp` (TOP21) | Näherung |
| Verdampfung (Te), Flüssigtemp. (Ty), EEV-Schritte | – | – | nicht vorhanden → Anzeige `--` |
| Abtauung | `binary_sensor.avarma_abtauung` | `main/Defrosting_State` (TOP26) | ✔ |
| Modus | `sensor.avarma_modus` | `main/Operating_Mode_State` (TOP4) | Heizen/Kühlen/Warmwasser |
| Fehler | `sensor.avarma_aktive_fehler` | `main/Error` (TOP44) | ✔ |
| Starts, Laufzeit, Abtauungen heute | `sensor.avarma_verdichterstarts_heute` … | aus Verdichter/Abtauung berechnet | ✔ |
| Gateway-Status | `binary_sensor.hausinstallation_avarma_status` | letzte Meldung < 5 min | ✔ |

**Was auf der Aquarea leer bleibt:**
- **Kältekreis-Ampel:** grau.
- **Füllmengen-Indizien:** „noch keine Daten“, weil die Diagnose-Sensoren aus avarma-ha fehlen.
- **Kältekreis-Schema:** zeigt Te, Ty und EEV als `--`.

Alle anderen Seiten funktionieren vollständig.

---

## Bedienung (schreibende Befehle)

Die Display-Seite *Bedienung* schreibt nach einem Bestätigungsdialog auf diese drei Entitäten. Der Adapter
leitet sie an HeishaMon weiter:

| Display | Entität | HeishaMon-Befehl | Achtung |
|---|---|---|---|
| Betrieb EIN/AUS | `select.hausinstallation_avarma_betrieb` | `commands/SetHeatpump` (1/0) | schaltet die Wärmepumpe |
| Vorlauf-Soll 25–45 °C | `number.hausinstallation_avarma_vorlauf_sollwert_heizen` | `commands/SetZ1HeatRequestTemperature` | **nur im Modus „direkte Temperatur“** (Heating_Mode = 1). Bei Heizkurve ist dieser Wert eine Verschiebung von −5 bis +5. Die Entität ist dann absichtlich „nicht verfügbar“. |
| Nachtmodus EIN/AUS | `select.hausinstallation_avarma_nachtmodus` | `commands/SetQuietModeSchedule` | schaltet nur den vorhandenen Flüstermodus-Zeitplan; die Zeiten stellst du an der Fernbedienung ein |

Die Felder **Beginn/Ende** des Nachtmodus haben auf der Aquarea kein Gegenstück. „Senden“ erzeugt dafür im
Home-Assistant-Protokoll eine Fehlermeldung, schaltet aber trotzdem den Zeitplan. Das ist harmlos.

**Display soll gar nichts schreiben?** Lösche im Adapter den Abschnitt „SCHREIBENDE ENTITÄTEN“. Die Seite *Bedienung*
zeigt dann nur `--`, und die Tasten bleiben ohne Wirkung.

---

## Texte am Display anpassen (optional)

Auf dem Display steht „Avarma 12 kW“ und „Monoblock-Wärmepumpe“. Zum Ändern:

1. In `esphome/avarma_display/04_oberflaeche.yaml` die Texte `"Avarma 12 kW"` und `"AVARMA 12 kW"` ersetzen, z. B. durch `"Aquarea 9 kW"`.
2. Das Gerätebild `geraet.svg` durch ein eigenes Bild ersetzen: gleicher Dateiname, Hochformat. Es wird auf 208 × 290 Pixel skaliert.
3. Neu installieren (ESPHome → Install → Wirelessly).

Mit einem KI-Assistenten geht das schneller, siehe [anleitung-ki-mcp.md](anleitung-ki-mcp.md).

---

## Warmwasser anzeigen?

HeishaMon liefert `main/DHW_Temp` (TOP10) und `main/DHW_Target_Temp` (TOP9). Wie man die Hydraulik-Seite um einen
Warmwasserspeicher erweitert, steht in [trennpuffer-warmwasser.md](trennpuffer-warmwasser.md). Als Fühler
nimmst du dort einen MQTT-Sensor auf `panasonic_heat_pump/main/DHW_Temp`.

[☕ Projekt unterstützen (PayPal)](https://www.paypal.me/git324)
