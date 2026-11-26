# Tion 3S — ESPHome bridge with a local control panel

[Русский](README.md) · **English**

An ESP32 firmware that turns a **Tion 3S** air breezer into a first-class Home
Assistant device and serves a self-contained control panel straight from the
board — no Tion cloud, no phone app required, works fully offline on your LAN.

<p align="center">
  <img src="docs/panel-dark.png" width="330" alt="Control panel /app, dark theme">
</p>

```
Tion 3S  ──BLE(GATT)──►  ESP32  ──Wi-Fi──►  Home Assistant
                           └──► local web UI /app (PWA)
```

---

## Features

- **Climate control**: mode (off / heat / fan-only / heat-cool), target
  temperature, fan speed 1–6, air intake (outdoor / recirculation / mixed),
  boost, button beeper — everything the stock Tion app offers.
- **Telemetry**: supply air temperature, outdoor air temperature, power draw,
  airflow (m³/h), BLE link RSSI, device errors, filter life, board uptime,
  Wi-Fi RSSI, ESP internal temperature.
- **Local panel `/app`**: dark/light theme, circular gauge, big touch targets,
  installable as a PWA. The whole page is embedded in the firmware, so it works
  even with the internet down.
- **“Reconnect BLE” button**: drops and re-establishes the GATT session with the
  breezer without rebooting the board (handy when the link is stuck in a
  `Connection fails 133` loop or the Tion phone app has grabbed the connection).
- **Home Assistant integration**: a climate entity, sensors, buttons (board
  restart, filter reset, pairing, BLE reconnect) and a persistent-connection
  switch.

## Hardware & requirements

| Item | Version / note |
|---|---|
| Board | ESP32-S3 (a plain ESP32 works too — swap the package in `packages`) |
| Breezer | Tion 3S (breezer firmware 0036 and compatible) |
| ESPHome | 2026.10.1 |
| External package | [dentra/esphome-tion](https://github.com/dentra/esphome-tion) `v2026.10.1` |

The MAC address in `substitutions.tion_mac_address` is **my breezer's MAC**.
Find yours with a BLE scanner (the device advertises as `Tion Breezer 3S`) and
put it there.

## Quick start

```bash
git clone https://github.com/MarchenkoOleg/tion-3s-esp32-panel.git
cd tion-3s-esp32-panel

cp secrets.yaml.example secrets.yaml    # Wi-Fi, api_key, AP password
$EDITOR tion-3s-ble.yaml                # replace tion_mac_address with yours

esphome run tion-3s-ble.yaml                             # first flash over USB
esphome upload --device 192.168.1.131 tion-3s-ble.yaml    # then OTA
```

After the first flash the board comes up as `tion-3s.local` (mDNS) and Home
Assistant discovers a **Tion 3S** device through the ESPHome integration
(encrypted native API).

## Control panel `/app`

Open `http://tion-3s.local/app` (or the board's IP).

What's on the page:

- circular gauge: supply air temperature, outdoor air temperature, **heater ON/OFF**
  and power as an estimate (`~1.5 kW`);
- `− / +` — target temperature;
- `МОЩНОСТЬ` (fan) 1–6 — fan speed;
- `РЕЖИМ` (mode) — Off / Heat / Fan only / Auto;
- `ЗАБОР ВОЗДУХА` (intake) — Outdoor / Recirculation / Mixed;
- `ТУРБО` — boost;
- `ЗВУК КНОПОК` — beeper;
- `Связь с бризером → 🔗 Переподключить BLE` — reconnect BLE;
- theme toggle (`◐` in the header): auto / light / dark.

The connection indicator is honest: the green dot is on only while the breezer
actually answers. Liveness is not taken from the climate entity (it keeps
reporting the last known values after a BLE drop) but from the **State Problem**
binary sensor, which the board raises when the breezer has been silent longer
than `state_timeout` (30 s). While the link is down the dot is red and the
numbers read `--`.

> UI labels are in Russian; the entities and logs are in English.

### How it works

The panel is a local component, [`components/niceui`](components/niceui).
It serves a few static pages and one POST endpoint:

| Method | URL | Purpose |
|---|---|---|
| GET | `/app` | the panel itself (HTML embedded in firmware) |
| GET | `/manifest.json`, `/sw.js`, `/appicon.png` | PWA assets |
| POST | `/appcmd?field=<field>&value=<value>` | control command |

`field` values: `target_temperature`, `fan_mode`, `mode`, `intake`, `boost`,
`sound`, `reconnect`.

Commands are not executed inside the HTTP handler: they are queued (an
`std::atomic` flag plus the payload) and applied in the main loop, so the HTTP
server never blocks on the BLE stack and the UI responds instantly.

Besides the panel, every entity is also available in the stock ESPHome web UI
(`http://tion-3s.local/`) and in Home Assistant.

## Main Home Assistant entities

| Entity | What it is |
|---|---|
| `climate.tion_3s_climate` | climate: mode, target temperature, fan speed |
| `select.tion_3s_air_intake` | air intake: outdoor / indoor / mixed |
| `sensor.tion_3s_outdoor_temperature` | outdoor air temperature |
| `sensor.tion_3s_power` | power draw, kW — an **estimate, not a measurement** (see below) |
| `binary_sensor.tion_3s_heater` | heater ON/OFF — the honest flag from the BLE packet |
| `sensor.tion_3s_productivity` | airflow, m³/h |
| `sensor.tion_3s_rssi` | BLE link RSSI to the breezer, dBm |
| `sensor.tion_3s_wifi_signal` | board Wi-Fi RSSI, dBm |
| `sensor.tion_3s_uptime` | board uptime, s |
| `sensor.tion_3s_filter_time_left` | filter life, days |
| `binary_sensor.tion_3s_state_problem` | breezer is not answering state requests |
| `button.tion_3s_restart` | restart the **board** |
| `button.tion_3s_ble_reconnect` | reconnect **BLE** (no reboot) |
| `button.tion_3s_pair` | re-pair with the breezer |
| `button.tion_3s_reset_filter` | reset filter life |
| `switch.tion_3s_persistent` | keep the BLE connection open |

## BLE troubleshooting

The BLE link between the board and the breezer is the most fragile part.
Typical symptoms:

| Log line | Meaning | What to do |
|---|---|---|
| `Connection fails. Status: 133` in a loop | the board cannot establish a GATT connection | press “Reconnect BLE”; if that does not help, power-cycle the **breezer** (unplug it for 10–15 s) |
| `Disconnected. Status: 22 / 19` | connected and immediately dropped | same; often means the Tion phone app took the BLE link |
| `Connection was not established for 5000 ms` | connection attempt timed out | reconnect again, check distance/interference |
| packets flow but `rssi ≈ −90` | link at the limit | move the board away from metal/microwave ovens, closer to the breezer |

Note: the breezer supports a **single** BLE connection. While the Tion app on
your phone holds it, the board gets `133`. The `switch.tion_3s_persistent` entity
controls the persistent connection — turn it off to free the BLE link for the
phone.

BLE logging is enabled in the `logger:` section — the `tion`, `vport` and
`esp32_ble` tags are set to `VERBOSE`/`DEBUG`.

### Optional external heartbeat

`last_updated` in Home Assistant is useless as a liveness signal (HA drops
identical states). For a truthful heartbeat, keep a tiny daemon next to it
(mine is an `esp-monitor` container) that subscribes to ESPHome
`subscribe_states` / `subscribe_logs` and writes:

- `esp_ble_heartbeat.csv` — `ts, uptime, wifi_rssi, ble_rssi, power, outdoor, productivity, power_age_s, outdoor_age_s`;
- `esp_watch.log` — `CONNECT / DISCONNECT / BOOT / ERROR`;
- `esp_raw_YYYYMMDD.log` — raw device logs.

`power_age_s ≈ 0–70` is normal, `> 600` means the link is frozen. That file is a
good base for HA push alerts (mine uses a `command_line` sensor).

## Known limitations

- **Power is not measured.** The breezer's BLE packet carries no wattage field at
  all: `sensor.tion_3s_power` is computed as the datasheet 1450 W heater constant
  (`TION_3S_HEATER_POWER`) plus a per-speed fan table (17/21/26/23/27/29 W), and
  only while the device reports the heater relay on. For the heater the figure is
  close to reality, for fan-only it is very rough. That is why the panel prints it
  as an estimate (`~1.5 kW`) and shows the heating fact separately, via
  `binary_sensor.tion_3s_heater`. Real watts require a metering smart plug.
- ESPHome's upstream `platform: ble_rssi` does not work while the breezer is
  connected over GATT (it stops advertising), so RSSI is read from `ble_client`.
- The panel is a single page with no authentication — it is meant for a trusted
  home network. Do not expose it to the internet.

## Credits

- [dentra/esphome-tion](https://github.com/dentra/esphome-tion) — the `tion`,
  `vport` and `vport_ble` components; none of this would exist without them.
- [ESPHome](https://esphome.io) — the framework and the native HA API.

## License

The panel code (`components/niceui`) — do whatever you want with it. The
`tion`/`vport` components are pulled in as an external package and follow the
upstream license.
