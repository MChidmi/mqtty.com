# Command line: mosquitto and MQTTX

## Mosquitto clients

`mosquitto-clients` (apt) or `mosquitto` (Homebrew).

```sh
# subscribe, print topics
mosquitto_sub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t 'home/#' -v

# publish
mosquitto_pub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t home/kitchen/led -m on

# publish a retained state
mosquitto_pub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t home/kitchen/led/state -m on -r

# clear a retained message
mosquitto_pub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t home/kitchen/led/state -n -r
```

`--tls-use-os-certs` needs Mosquitto 2.0+; older: `--capath /etc/ssl/certs` (Linux) or `--cafile /etc/ssl/cert.pem` (macOS). `-V mqttv5` for MQTT 5. `-r` sets the [retain](topics-and-access.md#retained-messages) flag.

## MQTTX

[MQTTX](https://mqttx.app): host `mqtts://broker.mqtty.com`, port `8883`, **SSL/TLS** on, **CA signed server certificate**. WebSockets: `wss://broker.mqtty.com`, port `8884`, path `/mqtt`.
