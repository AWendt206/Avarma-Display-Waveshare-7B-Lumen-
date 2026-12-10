# Vom Reihenpuffer zum Trennpuffer mit Warmwasserbereitung

Copyright (c) 2026 AWendt206 – https://github.com/AWendt206/

Das Display zeigt im Auslieferungszustand die Hydraulik der Beispielanlage: einen kleinen **Reihenpuffer (60 l)** und
zwei **500-l-Speicher in Reihe im Rücklauf**. Diese Anleitung erklärt:

1. **Hydraulik:** Was ein Umbau auf einen **Trennpuffer** mit **Warmwasserbereitung** bedeutet und worauf zu achten ist.
2. **Display:** Wie du die Seite *Hydraulik* darauf umstellst. Der YAML-Baustein ist fertig und geprüft.

> [!CAUTION]
> Änderungen an der Heizungshydraulik und vor allem an der **Trinkwasserinstallation** gehören in die Hände eines
> **Fachbetriebs**. Dazu zählen Sicherheitsgruppe, Ausdehnungsgefäß, Hygiene und Legionellenschutz (TrinkwV, DIN EN 806 / DIN 1988).
> Warmwasser-Funktionen und Reglerparameter der Wärmepumpe stellt der Installateur am Regler ein.
> Das Display und die Automationen dieses Projekts ändern **keine** Reglerparameter.
> Am Kältekreis (R290) arbeiten nur zertifizierte Fachbetriebe.

---

## Teil 1 – Hydraulik verstehen

### Reihenpuffer (heute)

```
WP ──Vorlauf──────────────────────────► Heizkreise
 ▲                                          │
 └── Puffer 60 l ◄── Speicher ◄── Speicher ◄┘  (Rücklauf, in Reihe)
```

- Das ganze Heizungswasser fließt durch die Speicher. Es gibt **eine Pumpe** und **keine Vermischung**.
- Vorteile: höchste Effizienz, weil die Vorlauftemperatur nicht durch Mischung sinkt, und mehr Wasservolumen für die Abtauung.
- Nachteil: Der Volumenstrom der Wärmepumpe hängt an den Heizkreisen. Schließen Thermostatventile, sinkt er.

### Trennpuffer (Ziel)

```
            Erzeugerkreis                  Verbraucherkreis
WP ──VL──► 3-Wege-Ventil ──► Trennpuffer ──► Pumpe ──► Heizkreise
 ▲               │            (oben)                    │
 │               ▼                                      │
 │       Warmwasserspeicher                             │
 │         (Wärmetauscher)                              │
 └──RL◄──────────┴────────── Trennpuffer (unten) ◄──────┘
```

- **Hydraulische Entkopplung:** Wärmepumpe und Heizkreise haben jeweils eine eigene Pumpe. Die Wärmepumpe bekommt immer ihren Mindestvolumenstrom, egal was die Thermostate machen.
- **Warmwasser:** Ein **3-Wege-Umschaltventil** schickt den Vorlauf bei Warmwasserbedarf in den Wärmetauscher des Warmwasserspeichers statt in den Puffer.

### Worauf achten?

| Thema | Empfehlung |
|---|---|
| **Effizienz** | Ein Trennpuffer mischt. Der Heizkreis-Vorlauf liegt typisch 1–3 K unter dem Wärmepumpen-Vorlauf, also muss die Wärmepumpe etwas wärmer fahren und die JAZ sinkt leicht. Volumenströme beider Kreise abgleichen: Primär ≥ Sekundär. |
| **Pufferanschlüsse** | Vier Anschlüsse, Ein- und Austritte mit Strömungsberuhigung (Prallblech, Tauchrohr), damit die Schichtung erhalten bleibt |
| **Puffergröße** | so groß wie nötig, so klein wie möglich. Richtwert Abtauung und Mindestlaufzeit: etwa 20–30 l je kW. Ein 500-l-Speicher kann als Trennpuffer weiterverwendet werden, wenn er vier Anschlüsse hat. |
| **Warmwasserspeicher** | Ein **wärmepumpengeeigneter** Speicher braucht eine große Tauscherfläche: grob ≥ 0,25 m² je kW Heizleistung, bei 12 kW also etwa 3 m² oder mehr. Alternativ ein Kombi- oder Hygienespeicher mit Frischwasserstation. |
| **Temperaturen** | Warmwasser 48–52 °C reicht im Alltag. Legionellenschutz nach Vorgabe, z. B. regelmäßig auf 60 °C, je nach Anlage mit Heizstab |
| **Steuerung** | Die Wärmepumpe braucht einen **Warmwasser-Fühlereingang** und einen **Ausgang für das 3-Wege-Ventil**. Prüfe im Handbuch, ob deine Anlage das hat, und lass es vom Installateur aktivieren. |
| **Pumpen** | Der Verbraucherkreis braucht eine eigene, möglichst geregelte Pumpe mit hydraulischem Abgleich |
| **Fühler** | je zwei Fühler pro Speicher (oben/unten), z. B. DS18B20 oder NTC an einem ESP32 oder Zigbee-Tauchhülsenfühler |

**Bei mehreren alten 500-l-Speichern in Reihe** gibt es zwei Möglichkeiten:
- einen als Trennpuffer behalten und den anderen stilllegen oder parallel als Volumen anschließen,
- oder den Reihenpuffer im Rücklauf behalten und nur das Warmwasser per 3-Wege-Ventil ergänzen. Das ist die einfachste und effizienteste Variante, wenn der Mindestvolumenstrom auch ohne Entkopplung sicher ist.

Bespreche das mit deinem Fachbetrieb.

---

## Teil 2 – Display umstellen

Ergebnis auf der Seite *Hydraulik*:
- Statt „Puffer 60 l“ und „Speicher 1/2“ erscheinen **Trennpuffer** (Fühler oben/unten) und **Warmwasser** (Fühler oben/unten, orange markiert).
- Dazu kommt ein roter Abzweig mit **3-Wege-Ventil** vom Vorlauf zum Warmwasserspeicher.

> Der Baustein wurde mit ESPHome 2026.11.2 auf gültige Konfiguration geprüft. Auf dem echten Display wurde diese Variante noch nicht angezeigt, die Koordinaten können also noch Feinschliff brauchen.

### Schritt 1 – Fühler in Home Assistant prüfen

Du brauchst vier Temperatursensoren, zum Beispiel:
`sensor.trennpuffer_oben`, `sensor.trennpuffer_unten`, `sensor.warmwasser_oben`, `sensor.warmwasser_unten`.
Hast du nur einen Fühler je Speicher, trag denselben Sensor zweimal ein.

### Schritt 2 – Seite *Hydraulik* ändern (`esphome/avarma_display/04_oberflaeche.yaml`)

Suche den Abschnitt von der Zeile

```yaml
        - image: {src: img_p60, x: 426, y: 352}
```

bis einschließlich der Zeile, die mit `- label: {id: ntc2,` beginnt (das sind 25 Zeilen). **Lösche ihn** und setze
stattdessen diesen Block ein (Einrückung: 8 Leerzeichen vor dem `-`):

```yaml
        # ---- Trennpuffer + Warmwasserspeicher (ersetzt Puffer 60 l + Speicher 1/2) ----
        # Abzweig Vorlauf -> 3-Wege-Ventil -> Warmwasserspeicher
        - line: {points: ["767,253", "767,290"], line_width: 14, line_color: 0xEF4444, line_opa: 22%, line_rounded: true}
        - line: {points: ["767,253", "767,290"], line_width: 4, line_color: 0xEF4444, line_opa: 100%, line_rounded: true}
        - obj: {x: 757, y: 243, width: 20, height: 20, radius: 4, bg_color: 0x0A2229, bg_opa: COVER, border_width: 2, border_color: 0xEF4444}
        - label: {x: 640, y: 266, text: "3-Wege-Ventil", styles: t_c, width: 120, long_mode: CLIP, text_align: RIGHT}
        # Trennpuffer
        - image: {src: img_sp500, x: 553, y: 290}
        - label: {x: 553, y: 312, text: "Trennpuffer", styles: t_cw, width: 114, long_mode: CLIP, text_align: CENTER}
        - label: {x: 553, y: 328, text: "500 l", styles: t_h, width: 114, long_mode: CLIP, text_align: CENTER}
        - obj: {x: 549, y: 373, width: 9, height: 9, radius: 4, bg_color: 0x22D3EE, bg_opa: COVER}
        - obj: {x: 561, y: 358, width: 98, height: 40, radius: 6, bg_color: 0x0A2229, bg_opa: COVER, border_width: 1, border_color: 0x22D3EE, opa: 92%}
        - label: {x: 561, y: 360, text: "oben", styles: t_c, width: 98, long_mode: CLIP, text_align: CENTER}
        - label: {id: ntc1, x: 561, y: 375, text: "—", styles: t_v, text_color: 0x93AAB3, width: 98, long_mode: CLIP, text_align: CENTER}
        - obj: {x: 549, y: 427, width: 9, height: 9, radius: 4, bg_color: 0x22D3EE, bg_opa: COVER}
        - obj: {x: 561, y: 412, width: 98, height: 40, radius: 6, bg_color: 0x0A2229, bg_opa: COVER, border_width: 1, border_color: 0x22D3EE, opa: 92%}
        - label: {x: 561, y: 414, text: "unten", styles: t_c, width: 98, long_mode: CLIP, text_align: CENTER}
        - label: {id: ntc2, x: 561, y: 429, text: "—", styles: t_v, text_color: 0x93AAB3, width: 98, long_mode: CLIP, text_align: CENTER}
        # Warmwasserspeicher
        - image: {src: img_sp500, x: 710, y: 290}
        - label: {x: 710, y: 312, text: "Warmwasser", styles: t_cw, width: 114, long_mode: CLIP, text_align: CENTER}
        - label: {x: 710, y: 328, text: "300 l", styles: t_h, width: 114, long_mode: CLIP, text_align: CENTER}
        - obj: {x: 706, y: 373, width: 9, height: 9, radius: 4, bg_color: 0xF59E0B, bg_opa: COVER}
        - obj: {x: 718, y: 358, width: 98, height: 40, radius: 6, bg_color: 0x0A2229, bg_opa: COVER, border_width: 1, border_color: 0xF59E0B, opa: 92%}
        - label: {x: 718, y: 360, text: "WW oben", styles: t_c, width: 98, long_mode: CLIP, text_align: CENTER}
        - label: {id: ntc3, x: 718, y: 375, text: "—", styles: t_v, text_color: 0x93AAB3, width: 98, long_mode: CLIP, text_align: CENTER}
        - obj: {x: 706, y: 427, width: 9, height: 9, radius: 4, bg_color: 0xF59E0B, bg_opa: COVER}
        - obj: {x: 718, y: 412, width: 98, height: 40, radius: 6, bg_color: 0x0A2229, bg_opa: COVER, border_width: 1, border_color: 0xF59E0B, opa: 92%}
        - label: {x: 718, y: 414, text: "WW unten", styles: t_c, width: 98, long_mode: CLIP, text_align: CENTER}
        - label: {id: ntc4, x: 718, y: 429, text: "—", styles: t_v, text_color: 0x93AAB3, width: 98, long_mode: CLIP, text_align: CENTER}
```

Liter und Namen kannst du in den `text:`-Feldern beliebig ändern.

### Schritt 3 – Fühler anbinden (`esphome/avarma_display/03_sensoren.yaml`)

Ganz unten **im Abschnitt `sensor:`** (also unter dem letzten Eintrag `- {platform: homeassistant, …}`) einfügen
und die vier Entitäts-IDs anpassen:

```yaml
  # ---- Speicherfühler (Trennpuffer + Warmwasser) – Entitäten anpassen ----
  - {platform: homeassistant, id: x_ntc1, entity_id: sensor.trennpuffer_oben, internal: true, on_value: [{lvgl.label.update: {id: ntc1, text: !lambda 'return id(fmt)(x, 1, "", " °C");', text_color: 0xE8F1F4}}]}
  - {platform: homeassistant, id: x_ntc2, entity_id: sensor.trennpuffer_unten, internal: true, on_value: [{lvgl.label.update: {id: ntc2, text: !lambda 'return id(fmt)(x, 1, "", " °C");', text_color: 0xE8F1F4}}]}
  - {platform: homeassistant, id: x_ntc3, entity_id: sensor.warmwasser_oben, internal: true, on_value: [{lvgl.label.update: {id: ntc3, text: !lambda 'return id(fmt)(x, 1, "", " °C");', text_color: 0xE8F1F4}}]}
  - {platform: homeassistant, id: x_ntc4, entity_id: sensor.warmwasser_unten, internal: true, on_value: [{lvgl.label.update: {id: ntc4, text: !lambda 'return id(fmt)(x, 1, "", " °C");', text_color: 0xE8F1F4}}]}
```

> Gilt auch ohne Umbau: Hast du Fühler an deinen bestehenden Speichern, bindest du mit genau diesen vier Zeilen
> die Anzeigen „NTC 1–4“ der Originalseite an. Schritt 2 lässt du dann einfach weg.

### Schritt 4 – Prüfen und installieren

ESPHome Builder → Gerät → **Validate**. Bei „Configuration is valid“ → **Install → Wirelessly**.

### Mit KI-Assistent

```text
Baue die Hydraulik-Seite nach docs/trennpuffer-warmwasser.md auf Trennpuffer + Warmwasser um.
Fühler: sensor.trennpuffer_oben, sensor.trennpuffer_unten, sensor.warmwasser_oben, sensor.warmwasser_unten.
Speichergrößen: Trennpuffer 300 l, Warmwasser 300 l. Validieren, installieren, Job prüfen.
```

Siehe [anleitung-ki-mcp.md](anleitung-ki-mcp.md).

[☕ Projekt unterstützen (PayPal)](https://www.paypal.me/git324)
