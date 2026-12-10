# avarma-display – 7″-Touch-Display „Lumen“ für die Avarma-Wärmepumpe

Ein Wand-Display für die Luft-Wasser-Wärmepumpe **Avarma 12 kW (R290)**: Das **Waveshare ESP32-S3-Touch-LCD-7B**
zeigt alle wichtigen Werte direkt aus Home Assistant – lokal, ohne Cloud, gebaut mit **ESPHome** und **LVGL**.
Version 2 bringt das Design **„Lumen“**: ruhige Startseite mit Metallring, Anlagenansicht mit Speichern,
sichere Bedienung mit Rückmeldung und eine klare Zustandslogik.

Ein Projekt von **AWendt206** – https://github.com/AWendt206/

[![Spenden mit PayPal](https://img.shields.io/badge/Projekt%20unterst%C3%BCtzen-PayPal-0070ba?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.me/git324)
[![YouTube-Video](https://img.shields.io/badge/Video-YouTube-ff0000?style=for-the-badge&logo=youtube&logoColor=white)](https://youtu.be/O87PPq3PWXw)

![Lumen – Übersicht](docs/images/01_uebersicht.jpg)

> [!WARNING]
> **Community-Projekt, keine Software des Herstellers.** Das Display zeigt eigene Auswertungen
> (Zustand, Trends, Prognose) – sie **ersetzen keine Schutzfunktion** der Wärmepumpe.
> Das Display kann nur drei Dinge schreiben: Betrieb EIN/AUS, Vorlauf-Sollwert (25–45 °C) und Nachtmodus –
> jeweils erst nach einem Bestätigungsdialog. Weitere Reglerparameter werden **nie** verändert.
> Arbeiten am Kältekreis (R290, brennbar) ausschließlich durch zertifizierte Fachbetriebe –
> **Kältemittel niemals selbst nachfüllen.**

## Inhalt

- [Screenshots](#screenshots)
- [Was das Display kann](#was-das-display-kann)
- [Zustandsanzeige](#zustandsanzeige)
- [Was du brauchst](#was-du-brauchst)
- [Schnellstart](#schnellstart)
- [Umstieg von v1](#umstieg-von-v1)
- [Dateien im Repository](#dateien-im-repository)
- [Anleitungen](#anleitungen)
- [Kompatibilität](#kompatibilität)
- [Unterstützen](#unterstützen)
- [Lizenz](#lizenz)

## Screenshots

| | |
|---|---|
| ![Übersicht](docs/images/01_uebersicht.jpg) **Übersicht** – Heiz-Sollwert im Metallring | ![Abtauung](docs/images/13_abtauung_frost.jpg) **Abtauung** – eisblauer Bogen mit Frost |
| ![Anlage](docs/images/02_anlage.jpg) **Anlage & Speicher** | ![Bedienen](docs/images/03_bedienen.jpg) **Bedienen** – nur mit Bestätigung |
| ![Menü](docs/images/04_menue.jpg) **Menü** | ![Hydraulik](docs/images/05_hydraulik.jpg) **Hydraulik** |
| ![Kältekreis](docs/images/06_kaeltekreis.jpg) **Kältekreis** | ![Füllmengen-Indizien](docs/images/07_fuellmengen.jpg) **Füllmengen-Indizien** |
| ![Analyse](docs/images/08_analyse.jpg) **Analyse** | ![Energie](docs/images/09_energie.jpg) **Energie** |
| ![Haus & Wetter](docs/images/10_haus_wetter.jpg) **Haus & Wetter mit Stromprognose** | ![Statistik](docs/images/11_statistik.jpg) **Statistik & Heizsaison** |
| ![System](docs/images/12_system.jpg) **System & Nachtschaltung** | |

Die Bilder sind Vorschauen aus dem Generator mit echten Messwerten; auf dem Gerät sieht es gleich aus.

## Was das Display kann

Unten gibt es vier Einstiege – **Übersicht · Anlage · Bedienen · Menü**. Über das Menü sind alle Fachseiten erreichbar.

| Seite | Inhalt |
|---|---|
| **Übersicht** | Heiz-Sollwert (P02) groß im Metallring, Vor-/Rücklauf, elektrische Leistung, Verdichterfrequenz, Starts/Abtauungen/Laufzeit heute. Antippen des Rings öffnet *Bedienen*. |
| **Anlage** | Wärmepumpe und zwei 500-l-Speicher mit je zwei Messpunkten (ohne Fühler: „— / Fühler nicht verbunden“), Reihenfolge im Rücklauf als Klartext |
| **Bedienen** | Betrieb EIN/AUS, Vorlauf-Soll 25–45 °C, Nachtmodus. Erst Entwurf, dann Bestätigung; „übernommen“ erst, wenn Home Assistant den Wert zurückmeldet (sonst nach 15 s Hinweis) |
| **Hydraulik** | Vorlauf rot, Rücklauf blau, Volumenstrom, Spreizung, **Aufheizzeit**, wärmster/kältester Raum |
| **Kältekreis** | Hoch-/Niederdruck, Heiß- und Sauggas, Expansionsventil, **Kältekreis-Ampel** |
| **Füllmengen-Indizien** | Unterkühlung, Ventilöffnung und Überhitzung im **Wochenverlauf** |
| **Analyse** | Starts, Laufzeit, Abtauungen, Kennwerte, Frequenzverlauf |
| **Energie** | Leistung, Tages-/Monatsverbrauch, Arbeitszahl, **Prognose 5 Tage** |
| **Haus & Wetter** | Raumtemperaturen, Met.no-Wetter, 5-Tage-Vorschau mit **Stromprognose je Tag** |
| **Statistik** | 12 Monate Strom und Wärme, **Heizsaison automatisch erkannt**, Vorsaison-Vergleich |
| **System** | Helligkeit, **Nachtschaltung**, **Auto-Dimmen**, Verbindung und Datenalter |

Komfort: Nach 2 Minuten ohne Bedienung springt das Display zur Übersicht zurück. Ist es gedimmt oder dunkel,
weckt die erste Berührung es nur auf – es wird nichts versehentlich ausgelöst.

**So entstehen die Zusatzwerte:**
- **Heizsaison:** beginnt am ersten Tag ab September mit mindestens 3 kWh Stromverbrauch und endet am letzten solchen Tag vor Juni.
- **Stromprognose:** lineare Regression „Tagesverbrauch gegen Tagesmittel der Außentemperatur“ über die Heiztage der letzten 31 Tage, angewendet auf die Wettervorhersage.
- **Aufheizzeit:** ein Verdichterlauf zählt erst als beendet, wenn der Verdichter mindestens 3 Minuten steht. Kurze Abtau-Stopps beenden ihn also nicht.

## Zustandsanzeige

Kopfzeile, Text im Ring und Lichtbogen folgen einer festen Reihenfolge (`lumen_state.h`):
**erst Datenquelle prüfen, dann Störung, dann Abtauung, dann Betrieb.**

| Zustand | Anzeige | Lichtbogen |
|---|---|---|
| Daten veraltet / fehlen | „Daten veraltet“ bzw. „Daten fehlen“ (bernstein) | aus – keine Behauptung über die Anlage |
| Störung / Alarm | „Störung: …“ (bernstein) | bernstein |
| Abtauung (bestätigt, Daten frisch) | „Abtauung läuft“ | eisblau, **Frost-Ebene** auf dem Ring |
| Verdichter läuft | „Verdichter läuft“ + Betriebsart | violett, langsam umlaufend |
| Bereit / Heizpause | „Bereit · Verdichter steht“ | gedämpftes Violett, ruhig |
| Betrieb AUS | „Anlage ausgeschaltet“ | dunkel, halb transparent |

Farbe ist nie das einzige Signal – jeder Zustand steht auch als Text da.

## Was du brauchst

| Was | Hinweis |
|---|---|
| **Waveshare ESP32-S3-Touch-LCD-7B** (1024 × 600) | Netzteil 5 V/2 A über USB-C |
| **Home Assistant** ab 2026.11 mit **ESPHome Device Builder** (App) | ESPHome 2026.11 oder neuer |
| Projekt **[avarma-ha](https://github.com/AWendt206/)** | liefert die Wärmepumpen-Sensoren (`hausinstallation_avarma_*`) und die Auswertungen (`avarma_*`) |
| eine **Strommessung** der Wärmepumpe | als `sensor.avarma_strom_*` (Adapter in avarma-ha) |
| **Met.no**-Wetter (`weather.forecast_home`) | Standard-Integration von Home Assistant |
| Raum-Temperatursensoren (optional) | bis zu 5, frei wählbar |
| empfohlen: **Gateway-Herzschlag** | ein Uptime-Sensor im Gateway verhindert falsches „Daten veraltet“ → [Anleitung](docs/gateway-herzschlag.md) |

Andere Wärmepumpe? Für **Panasonic Aquarea mit HeishaMon** gibt es eine eigene Anleitung → [docs/panasonic-aquarea-heishamon.md](docs/panasonic-aquarea-heishamon.md).

## Schnellstart

> Ganz neu bei ESPHome? → **[Schritt-für-Schritt-Anleitung für Einsteiger](docs/anleitung-einsteiger.md)**
> Mit KI-Assistent? → **[KI-Briefing (MCP)](docs/KI-BRIEFING-MCP.md)** in den Chat geben.

1. `homeassistant/packages/avarma_display.yaml` nach `/config/packages/` kopieren (Packages müssen in der
   `configuration.yaml` aktiviert sein) und Home Assistant neu starten.
2. Im ESPHome-Ordner (`/config/esphome/`) ablegen: `esphome/avarma-display.yaml` und den Ordner `esphome/avarma_display/`.
3. `secrets.yaml` im ESPHome-Ordner um die Einträge aus `esphome/secrets.example.yaml` ergänzen.
4. In `avarma-display.yaml` unter `substitutions` deine Raumsensoren eintragen.
5. **Erstes Flashen per USB-C**, danach Updates per WLAN (OTA).
6. In Home Assistant das neue ESPHome-Gerät hinzufügen und in den Geräteoptionen
   **„Gerät darf Home-Assistant-Aktionen ausführen“** aktivieren. Ohne diese Freigabe funktioniert *Bedienen* nicht, alles andere schon.
7. **Prüfen:** Einstellungen → Geräte → Avarma Display → Firmware-Version mit **Datum und Uhrzeit** des Builds.

> [!IMPORTANT]
> „OTA successful“ heißt nicht, dass die neue Firmware läuft. Stürzt sie beim Start ab, fällt der ESP32 still auf die
> alte Version zurück. Deshalb nach jedem Update die **Build-Zeit** in der Firmware-Version prüfen.
> `watchdog_timeout: 30s` in der Hauptdatei verhindert genau diesen Absturz – nicht entfernen.

## Umstieg von v1

1. Alten Ordner `/config/esphome/avarma_display/` **komplett löschen** und den neuen hineinkopieren
   (neu: `06_seiten_lumen.yaml`, `lumen_state.h`, `lumen_*.svg`; entfallen: `geraet.svg`).
2. Neue `avarma-display.yaml` nehmen und deine `substitutions` (Räume, Name) übertragen –
   unter `packages:` kommt `seiten_lumen` dazu.
3. `homeassistant/packages/avarma_display.yaml` ersetzen (Datenalter nutzt jetzt den Gateway-Herzschlag, falls vorhanden)
   und Home Assistant neu starten bzw. Template-Entitäten neu laden.
4. Installieren und Build-Zeit prüfen. Die Einstellungen (Helligkeit, Nachtschaltung) bleiben erhalten.

Die klassische Oberfläche bleibt als Release **v1.0.1** verfügbar.

## Dateien im Repository

```
avarma-display/
├── esphome/
│   ├── avarma-display.yaml          ← Hauptdatei (Gerätename, Räume, Hardware)
│   ├── secrets.example.yaml         ← Vorlage für deine secrets.yaml
│   └── avarma_display/
│       ├── 01_basis.yaml            ← Schriften, Bilder, Globals, Zeit, lumen_state.h
│       ├── 02_skripte.yaml          ← Logik (Zustand, Navigation, Dimmen, Bedienen, Statistik, Prognose)
│       ├── 03_sensoren.yaml         ← alle Home-Assistant-Entitäten
│       ├── 04_oberflaeche.yaml      ← Stile, Kopfzeile, Navigation, Dialog; Übersicht, Hydraulik, Kältekreis
│       ├── 05_seiten.yaml           ← Analyse, Energie, Haus & Wetter, Bedienen
│       ├── 06_seiten_lumen.yaml     ← System, Menü, Statistik, Füllmengen-Indizien, Anlage
│       ├── lumen_state.h            ← Zustandslogik (Quelle → Störung → Abtauung → Betrieb)
│       └── *.svg                    ← Metallring, Wärmepumpe, Speicher, Frost, Fachseiten-Grafiken
├── homeassistant/
│   ├── packages/avarma_display.yaml ← Helfer + 4 Automationen (schreiben nichts an die WP)
│   └── optional/heishamon_adapter.yaml
└── docs/
    ├── anleitung-einsteiger.md      ← Schritt für Schritt für Einsteiger
    ├── KI-BRIEFING-MCP.md           ← Briefing für KI-Assistenten (in den Chat geben)
    ├── anleitung-ki-mcp.md          ← MCP einrichten, Aufbau, Beispiel-Aufträge
    ├── gateway-herzschlag.md        ← kein falsches „Daten veraltet“
    ├── panasonic-aquarea-heishamon.md
    ├── trennpuffer-warmwasser.md
    ├── Handbuch_Display_Hofman_Energy.pdf ← Handbuch zu v1 (klassisches Design)
    └── images/
```

## Anleitungen

| Anleitung | Für wen |
|---|---|
| **[Schritt für Schritt für Einsteiger](docs/anleitung-einsteiger.md)** | ohne Vorwissen vom Auspacken bis zum fertigen Display |
| **[KI-Briefing (MCP)](docs/KI-BRIEFING-MCP.md)** | diese Datei gibst du deinem KI-Assistenten – er installiert und ändert dann nach festen Regeln |
| **[Display mit KI-Assistent (MCP) anpassen](docs/anleitung-ki-mcp.md)** | MCP-Server einrichten, Dateiaufbau, Beispiel-Aufträge |
| **[Gateway-Herzschlag](docs/gateway-herzschlag.md)** | „Daten veraltet“ erscheint, obwohl alles läuft |
| **[Panasonic Aquarea mit HeishaMon](docs/panasonic-aquarea-heishamon.md)** | Umbau für Aquarea-Wärmepumpen |
| **[Trennpuffer mit Warmwasser](docs/trennpuffer-warmwasser.md)** | Hydraulik mit Trennpuffer und Warmwasserbereitung abbilden (bezieht sich noch auf die v1-Hydraulikseite) |
| [Handbuch als PDF](docs/Handbuch_Display_Hofman_Energy.pdf) | beschreibt v1 (klassisches Design); Installation und Hardware gelten weiter |

## Video

[![Video ansehen](docs/images/video-thumbnail.jpg)](https://youtu.be/O87PPq3PWXw)

▶ **https://youtu.be/O87PPq3PWXw** – Rundgang durch die v1-Oberfläche.

## Kompatibilität

- Getestet mit ESPHome 2026.11.2, LVGL 9, ESP-IDF 5.5, Home Assistant 2026.11/12.
- Firmware-Größe ca. 2,75 MB (70 % der OTA-Partition bei 8 MB Flash).
- Display: nur **Waveshare ESP32-S3-Touch-LCD-7B**. Andere Displays brauchen einen anderen Hardware-Block,
  und bei anderer Auflösung müssen die Koordinaten angepasst werden.
- Wärmepumpe: Avarma 12 kW über [avarma-ha](https://github.com/AWendt206/). Andere Wärmepumpen sind über Adapter-Sensoren möglich
  (Beispiel: [Panasonic Aquarea](docs/panasonic-aquarea-heishamon.md)).

## Unterstützen

Dir gefällt das Projekt und es spart dir Zeit? Über eine kleine Spende freue ich mich sehr:

[![Spenden mit PayPal](https://img.shields.io/badge/Spenden%20mit-PayPal-0070ba?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.me/git324)

Fehler, Fragen und Ideen gerne als [Issue](../../issues).

## Lizenz

MIT-Lizenz – Copyright (c) 2026 AWendt206 – siehe [LICENSE](LICENSE). Das gilt auch für die Lumen-Grafiken
(Metallring, Wärmepumpe, Speicher, Frost).
Hardware-Pinbelegung nach [agillis/esphome-modular-lvgl-buttons](https://github.com/agillis/esphome-modular-lvgl-buttons).
Icons: [Material Design Icons](https://pictogrammers.com/library/mdi/) (Apache 2.0), Schrift: Open Sans (SIL Open Font License 1.1, wird beim Kompilieren von Google Fonts geladen).
„Avarma“, „Panasonic“ und „Aquarea“ sind Marken ihrer jeweiligen Inhaber. Dieses Projekt steht in keiner Verbindung zu ihnen.
