# Schritt für Schritt: Das Display für Einsteiger

Copyright (c) 2026 AWendt206 – https://github.com/AWendt206/

Diese Anleitung setzt **kein Vorwissen** voraus. Du brauchst etwa 1–2 Stunden.
Jeder Schritt endet mit einer kleinen **✅ Kontrolle** – geh erst weiter, wenn sie passt.

> [!IMPORTANT]
> Voraussetzung ist, dass deine Wärmepumpe bereits in Home Assistant läuft – mit dem Projekt
> [avarma-ha](https://github.com/AWendt206/) (ESP32 am RS485-Bus plus Pakete). Wenn in Home Assistant noch keine Werte wie
> `sensor.hausinstallation_avarma_vorlauftemperatur` zu sehen sind, richte zuerst avarma-ha ein.

---

## Schritt 0 – Einkaufsliste

| Teil | Hinweis |
|---|---|
| Waveshare **ESP32-S3-Touch-LCD-7B** | genau dieses Modell (7″, 1024 × 600). Die Variante ohne „B“ hat eine andere Pinbelegung. |
| USB-C-Kabel **mit Datenleitungen** | reine Ladekabel funktionieren beim Flashen nicht |
| USB-Netzteil 5 V / mindestens 2 A | für den Dauerbetrieb an der Wand |
| PC oder Laptop mit Chrome oder Edge | nur für das allererste Flashen |

---

## Schritt 1 – Backup machen

In Home Assistant: **Einstellungen → System → Backups → Backup erstellen**.

✅ **Kontrolle:** Das Backup steht mit dem heutigen Datum in der Liste.

---

## Schritt 2 – Benötigte Apps (Add-ons) installieren

1. **Einstellungen → Apps (Add-ons) → App-Store**.
2. **ESPHome Device Builder** installieren, starten und „In Seitenleiste anzeigen“ einschalten.
3. **File editor** installieren (damit kopierst du die Dateien bequem im Browser), starten und in der Seitenleiste anzeigen.

✅ **Kontrolle:** In der linken Seitenleiste siehst du „ESPHome Builder“ und „File editor“.

---

## Schritt 3 – Packages in Home Assistant einschalten (einmalig)

1. **File editor** öffnen und die Datei `/config/configuration.yaml` öffnen.
2. Prüfe, ob es schon diesen Block gibt. Wenn nicht, füge ihn ganz unten ein:

   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   ```

   Gibt es `homeassistant:` schon, ergänze nur die eingerückte Zeile `packages: …` darunter.
3. Speichern (Diskettensymbol).
4. Lege einen Ordner `/config/packages` an, falls er fehlt (Ordnersymbol → „New folder“).

✅ **Kontrolle:** **Entwicklerwerkzeuge → YAML → Konfiguration prüfen** meldet „Konfiguration in Ordnung“.

---

## Schritt 4 – Das Home-Assistant-Paket kopieren

1. Aus diesem Repository die Datei `homeassistant/packages/avarma_display.yaml` herunterladen
   (Datei anklicken → Download-Symbol).
2. Im File editor in den Ordner `/config/packages` wechseln → Hochladen-Symbol → Datei auswählen.
3. **Entwicklerwerkzeuge → YAML → Konfiguration prüfen**, danach **Neu starten**.

✅ **Kontrolle:** Unter **Einstellungen → Automationen** stehen vier neue Automationen
(„Display – Wettervorschau aktualisieren“ usw.).
Unter **Entwicklerwerkzeuge → Zustände** liefert die Suche nach `display_wetter_tag_1` einen Text wie `Mi|cloudy|3.0|-1.6|0.4`.

> Die Werte für *Statistik*, *Heizsaison* und *Prognose* erscheinen spätestens nach einer Stunde. Für die
> Prognose braucht Home Assistant mindestens 7 Heiztage in der Statistik.

---

## Schritt 5 – Die Display-Dateien in den ESPHome-Ordner kopieren

1. Im File editor in den Ordner `/config/esphome` wechseln.
2. Die Datei `esphome/avarma-display.yaml` hochladen.
3. Einen neuen Ordner `avarma_display` anlegen, hineinwechseln und **alle Dateien** aus `esphome/avarma_display/`
   hochladen (5 × `.yaml`, 4 × `.svg`).

✅ **Kontrolle:** So sieht der Ordner jetzt aus:

```
/config/esphome/
├── avarma-display.yaml
├── secrets.yaml
└── avarma_display/
    ├── 01_basis.yaml … 06_seiten_lumen.yaml
    ├── lumen_state.h
    └── lumen_*.svg, aussengeraet.svg, puffer60.svg, speicher500.svg
```

---

## Schritt 6 – Geheimnisse eintragen (secrets.yaml)

1. Im File editor `/config/esphome/secrets.yaml` öffnen (gibt es sie nicht: neu anlegen).
2. Diese Zeilen ergänzen und **deine** Werte eintragen:

   ```yaml
   wifi_ssid: "DEIN_WLAN"
   wifi_password: "DEIN_WLAN_PASSWORT"
   display_api_key: "…"
   display_ota_password: "ein-langes-passwort"
   display_ap_password: "fallback-passwort"
   ```

3. **API-Schlüssel erzeugen:** Öffne https://esphome.io/components/api.html. Dort steht unter „encryption“ ein
   Feld, das bei jedem Laden einen zufälligen Schlüssel erzeugt. Kopiere ihn in `display_api_key`.

> [!CAUTION]
> Die `secrets.yaml` enthält deine Passwörter. Lade sie **nie** auf GitHub oder in ein Forum hoch.

---

## Schritt 7 – Deine Räume eintragen

1. `/config/esphome/avarma-display.yaml` öffnen.
2. Ganz oben unter `substitutions` stehen fünf Räume. Für jeden Raum:
   - `raumX_name`: der Name, der auf dem Display erscheint (kurz halten, z. B. „Bad“).
   - `raumX_sensor`: die Entitäts-ID deines Temperatursensors.
3. **Wo finde ich die Entitäts-ID?** Unter **Einstellungen → Geräte & Dienste → Entitäten** nach „Temperatur“ suchen,
   die Entität anklicken, auf das Zahnrad klicken und die **Entitäts-ID** kopieren (z. B. `sensor.bad_temperatur`).
4. Hast du weniger als fünf Räume, trag einen vorhandenen Sensor doppelt ein. Das Display zeigt dann eben zweimal denselben Wert.

> Für „wärmster/kältester Raum“ auf der Seite *Hydraulik* werden die Räume 1–3 verglichen.

---

## Schritt 8 – Erstes Flashen per USB

1. Das Display per USB-C an deinen **PC** anschließen (nicht an den Home-Assistant-Rechner).
2. **ESPHome Builder** öffnen. Das Gerät „avarma-display“ erscheint als Kachel.
   Falls nicht: oben rechts auf die drei Punkte → „Neu laden“.
3. Auf der Kachel **⋮ → Install → „Plug into this computer“** wählen.
4. Warten, bis das Kompilieren fertig ist. Das dauert beim ersten Mal **10–20 Minuten**, danach geht es schneller.
5. „Download project“ wählen, dann auf **https://web.esphome.io** → „Connect“ → den COM-Port wählen → „Install“ →
   die heruntergeladene `.bin`-Datei auswählen.

✅ **Kontrolle:** Das Display startet und zeigt die Oberfläche, zunächst mit `--` statt Werten.

> **Klappt die Verbindung nicht?** Halte am Display die Taste **BOOT** gedrückt, drück kurz **RESET** und lass BOOT dann los.
> Danach erneut „Connect“ versuchen.

---

## Schritt 9 – Mit Home Assistant verbinden

1. Das Display ans Netzteil an der Wand hängen. Es verbindet sich mit dem WLAN.
2. Home Assistant meldet unter **Einstellungen → Geräte & Dienste** „Neues Gerät gefunden: Avarma Display“.
   **Konfigurieren** klicken. Fragt Home Assistant nach einem Schlüssel, ist es der `display_api_key` aus Schritt 6.
3. **Wichtig für die Seite *Bedienen*:** ESPHome-Integration → Gerät „Avarma Display“ → **Optionen (Zahnrad)** →
   **„Gerät darf Home-Assistant-Aktionen ausführen“** einschalten.

✅ **Kontrolle:** Nach etwa einer Minute erscheinen Temperaturen auf der Übersicht. Oben rechts steht der Anlagenzustand (z. B. *Verdichter läuft*) und darunter **Daten aktuell · … s**.

---

## Schritt 10 – Einstellen am Display

**So ist das Display aufgebaut (Lumen):** Unten gibt es vier Einstiege.
- **Übersicht** – Metallring mit dem Heiz-Sollwert, links Vor-/Rücklauf, rechts Leistung und Frequenz, darunter Starts, Abtauungen und Laufzeit von heute. Der Lichtbogen im Ring zeigt den Zustand: violett = Heizbetrieb, eisblau (mit Frost) = Abtauung, bernstein = Störung oder Daten veraltet.
- **Anlage** – Wärmepumpe und zwei 500-l-Speicher; „Technische Details“ führt zur Hydraulik.
- **Bedienen** – Betrieb, Vorlauf-Soll und Nachtmodus. Erst einstellen, dann bestätigen; das Display zeigt erst „übernommen“, wenn Home Assistant den neuen Wert zurückmeldet.
- **Menü** – alle Fachseiten: Kältekreis, Analyse, Energie, Haus & Wetter, Statistik, Füllmengen-Indizien, System.

**Menü → System:**
- **Helligkeit** mit dem Schieberegler einstellen.
- **Nachtschaltung** auf *Ein*, dann Beginn und Ende sowie die Helligkeit nachts wählen (*Aus*, *10 %* oder *30 %*).
- **Auto-Dimmen nach 5 min:** Tagsüber wird auf 30 % der eingestellten Helligkeit gedimmt.

Diese Einstellungen bleiben auch nach einem Stromausfall erhalten.

---

## Updates später

Neue Version aus GitHub? Ersetze die Dateien in `/config/esphome/avarma_display/`. Die Hauptdatei mit deinen
Räumen behältst du, nur bei Hinweisen im CHANGELOG musst du sie anpassen. Dann im ESPHome Builder
**Install → „Wirelessly“** wählen.

> [!IMPORTANT]
> **Umstieg von v1 auf v2 (Lumen):** Lösche den alten Ordner `avarma_display/` komplett und kopiere den neuen hinein.
> In der Hauptdatei `avarma-display.yaml` kommt unter `packages:` die Zeile
> `seiten_lumen: !include avarma_display/06_seiten_lumen.yaml` dazu – am einfachsten die neue Hauptdatei nehmen
> und nur deine `substitutions` (Räume) übertragen. Das Home-Assistant-Paket ebenfalls ersetzen.

**Nach jedem Update prüfen:** Einstellungen → Geräte → Avarma Display → **Firmware-Version mit Datum und Uhrzeit**.
Steht dort noch die alte Zeit, ist das Gerät nach dem Update auf die alte Firmware zurückgefallen (siehe Fehlersuche).

---

## Fehlersuche

| Problem | Lösung |
|---|---|
| Überall `--` | Ist das Gerät in Home Assistant hinzugefügt (Schritt 9)? Liefert avarma-ha Werte? |
| Oben steht „Daten veraltet“ | Das Wärmepumpen-Gateway hat länger als 5 Minuten nichts gemeldet – prüfe den ESP32 an der Wärmepumpe. Erscheint die Meldung immer wieder kurz, obwohl alles läuft: den Herzschlag-Sensor einbauen → [gateway-herzschlag.md](gateway-herzschlag.md). |
| Statistik, Prognose oder Saison leer | Automationen aktiv? Gibt es `sensor.avarma_strom_energie`? Bis zu 1 Stunde warten. |
| Ein Raum zeigt `--` | Die Entitäts-ID in `substitutions` ist falsch geschrieben. |
| *Bedienen* reagiert nicht | Die Freigabe „Gerät darf Home-Assistant-Aktionen ausführen“ fehlt (Schritt 9). |
| Display bleibt schwarz | Im Menü *System* die Nachtschaltung prüfen. Berührung weckt das Display. Notfalls in Home Assistant die Entität „Display Hintergrundlicht“ einschalten. |
| Nach einem Update sieht alles aus wie vorher | Unter Einstellungen → Geräte → Avarma Display die **Firmware-Version (Datum)** prüfen. Bleibt das alte Datum, ist das Gerät nach dem Update abgestürzt und auf die alte Firmware zurückgefallen. Prüfe, dass in `avarma-display.yaml` `watchdog_timeout: 30s` steht. |
| Kompilieren bricht ab | ESPHome-Version prüfen (mindestens 2026.11) und die Fehlermeldung im Log als Issue melden. |

Hilfe gibt es über die [Issues](../../../issues). Wenn dir die Anleitung geholfen hat:
[☕ Spenden mit PayPal](https://www.paypal.me/git324)
