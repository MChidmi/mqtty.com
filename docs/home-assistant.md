# Home Assistant with mqtty

Home Assistant connects to mqtty through its built-in **MQTT** integration. Your devices publish to mqtty from anywhere, and Home Assistant shows, records and automates them. No port forwarding, no broker add-on to maintain.

## 1. A credential for Home Assistant

In the [mqtty dashboard](https://mqtty.com/dashboard/), create a credential labelled `Home Assistant` with **Full access** (or **Read only** if it only displays data).

## 2. Add the MQTT integration

1. In Home Assistant: **Settings → Devices & services → Add integration → MQTT**.
2. Broker: `broker.mqtty.com`, port `8883`, the username and password.
3. Open **Advanced options**: set **Broker certificate validation** to **Auto**, and the transport to **TCP**. Give it a fixed client ID, like `home-assistant`.

## 3. Sensors and switches

In `configuration.yaml`:

```yaml
mqtt:
  sensor:
    - name: "Kitchen temperature"
      state_topic: "home/kitchen/temp"
      unit_of_measurement: "°C"
      device_class: temperature
  switch:
    - name: "Kitchen LED"
      command_topic: "home/kitchen/led"
      state_topic: "home/kitchen/led/state"
      payload_on: "on"
      payload_off: "off"
```

## MQTT discovery

Devices running ESPHome, Tasmota or Zigbee2MQTT can announce themselves with MQTT discovery (`homeassistant/...` topics). Give those devices a credential whose access covers both their own topics and the discovery topics (for example **Full access**), or their discovery messages are refused.

ESPHome also subscribes to `esphome/discover` by default. If its credential only allows its own prefix, set `discovery: false` under `mqtt:` in its YAML, or allow those topics.

## Sending from Home Assistant without MQTT

See the `rest_command` example in the [HTTP API guide](http-api.md).
