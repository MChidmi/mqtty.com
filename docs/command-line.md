# Command line: mosquitto and MQTTX

## Mosquitto clients

Install `mosquitto-clients` (Debian, Ubuntu, Raspberry Pi OS) or `mosquitto` (Homebrew).

```sh
# subscribe to everything under home/, and print topics
mosquitto_sub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t 'home/#' -v

# publish
mosquitto_pub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t home/kitchen/led -m on

# publish a retained state
mosquitto_pub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t home/kitchen/led/state -m on -r

# clear a retained message: an empty retained message
mosquitto_pub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t home/kitchen/led/state -n -r
```

`--tls-use-os-certs` uses the certificates your computer already trusts: nothing to download. It needs Mosquitto 2.0 or newer; on an older one use `--capath /etc/ssl/certs` (Linux) or `--cafile /etc/ssl/cert.pem` (macOS). Add `-V mqttv5` for MQTT 5.

## MQTTX

In [MQTTX](https://mqttx.app), create a connection: host `mqtts://broker.mqtty.com`, port `8883`, your username and password, **SSL/TLS** on with **CA signed server certificate**. For WebSockets: `wss://broker.mqtty.com`, port `8884`, path `/mqtt`.
