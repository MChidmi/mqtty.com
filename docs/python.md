# Python (paho-mqtt)

```sh
pip install paho-mqtt
```

Scripts: [`examples/python`](../examples/python).

## Publish

```python
import paho.mqtt.client as mqtt

c = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="pi-logger")
c.username_pw_set("mq-xxxxxxxxxx", "YOUR_PASS")
c.tls_set()                       # the system's trusted certificates
c.connect("broker.mqtty.com", 8883)
c.loop_start()
c.publish("home/pi/cpu_temp", "48.2", qos=1).wait_for_publish()
c.loop_stop()
c.disconnect()
```

## Subscribe

```python
def on_connect(client, userdata, flags, reason_code, properties):
    client.subscribe("home/#")

def on_message(client, userdata, msg):
    print(msg.topic, msg.payload.decode())

c = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="pi-listener")
c.username_pw_set("mq-xxxxxxxxxx", "YOUR_PASS")
c.tls_set()
c.on_connect = on_connect
c.on_message = on_message
c.connect("broker.mqtty.com", 8883)
c.loop_forever()
```

Subscribe in `on_connect` so it survives reconnects; a fixed `client_id` keeps a [persistent session](troubleshooting.md#messages-dont-arrive). paho-mqtt 1.x: drop `CallbackAPIVersion` and use the old callback signatures.

## Over WebSockets

```python
c = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="pi-ws", transport="websockets")
c.ws_set_options(path="/mqtt")
c.tls_set()
c.connect("broker.mqtty.com", 8884)
```
