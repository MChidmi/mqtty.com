# Home Assistant with MQTTY.com

The built-in **MQTT** integration, pointed at MQTTY.com instead of a local Mosquitto add-on.

## Integration

**Settings → Devices & services → Add integration → MQTT**:

| Field | Value |
|---|---|
| Broker / port | `broker.mqtty.com` / `8883` |
| Username / password | A [credential](getting-started.md#credentials) with [**Full access**](topics-and-access.md#credential-access) (or **Read only** for display only) |
| Advanced → Broker certificate validation | **Auto** |
| Advanced → Transport | **TCP** |
| Advanced → Client ID | Fixed, like `home-assistant` |

## Sensors and switches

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

## Discovery

ESPHome, Tasmota and Zigbee2MQTT publish to `homeassistant/…`. A credential limited to its own [prefix](topics-and-access.md#credential-access) gets those [refused](https://mqtty.com/docs/rules/#disallowed-topics): give such devices **Full access**. ESPHome also subscribes to `esphome/discover`; with a prefix-only credential set `discovery: false` under `mqtt:`.

Sending over HTTPS instead: the `rest_command` example in the [HTTP API](http-api.md).
