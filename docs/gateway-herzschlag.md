# Gateway-Herzschlag: kein falsches „Daten veraltet“ mehr

Copyright (c) 2026 AWendt206 – https://github.com/AWendt206/

Das Display zeigt **„Daten veraltet“**, wenn das Wärmepumpen-Gateway länger als 300 Sekunden nichts gemeldet hat.
Gemessen wird das vom Helfer `sensor.avarma_gateway_datenalter` aus dem Home-Assistant-Paket.

## Das Problem

Home Assistant bekommt von einem ESPHome-Sensor nur dann eine Meldung, wenn sich sein **Wert ändert**.
Ohne Herzschlag misst der Helfer die Zeit seit der letzten Meldung der **Außentemperatur**. Bleibt die Außentemperatur
ein paar Minuten gleich, wächst das „Datenalter“ – obwohl das Gateway einwandfrei läuft. In der Praxis wurden so
Lücken von über 12 Minuten gemessen, während alle anderen Werte frisch waren.

## Die Lösung

Ein **Laufzeit-Sensor** (uptime) im Gateway ändert sich jede Minute und meldet sich daher garantiert.
Das Home-Assistant-Paket nutzt ihn automatisch, sobald er existiert – du musst am Paket nichts ändern.

### 1. Sensor im Gateway ergänzen

In der ESPHome-Konfiguration des **Wärmepumpen-Gateways** (nicht des Displays!) unter `sensor:` ergänzen:

```yaml
sensor:
  # … deine bestehenden Sensoren …
  - platform: uptime
    name: "Laufzeit Gateway"
    update_interval: 60s
    entity_category: diagnostic
```

Der Sensor liest **nichts** von der Wärmepumpe und schreibt nichts – er zählt nur die Betriebszeit des ESP32.

### 2. Gateway neu flashen

Im ESPHome Builder beim Gateway **Install → Wirelessly**.

### 3. Prüfen

- In Home Assistant gibt es die Entität `sensor.hausinstallation_avarma_laufzeit_gateway`
  (der Name hängt vom Gerätenamen deines Gateways ab).
- **Entwicklerwerkzeuge → Zustände** → `sensor.avarma_gateway_datenalter`: Der Wert bleibt jetzt dauerhaft
  unter etwa 60 Sekunden.

> [!NOTE]
> Heißt dein Gateway anders, sodass die Entität nicht `sensor.hausinstallation_avarma_laufzeit_gateway` heißt,
> passe den Namen im Paket `avarma_display.yaml` beim Sensor „Avarma Gateway Datenalter“ an.

[☕ Projekt unterstützen (PayPal)](https://www.paypal.me/git324)
