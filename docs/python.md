# Python (paho-mqtt)

```sh
pip install paho-mqtt
```

The scripts are in [`examples/python`](../examples/python).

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

Subscribing in `on_connect` means the subscription comes back after every reconnect.

paho-mqtt 1.x has no `CallbackAPIVersion`: use `mqtt.Client(client_id="pi-logger")` and the older callback signatures.

## Over WebSockets

```python
c = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="pi-ws", transport="websockets")
c.ws_set_options(path="/mqtt")
c.tls_set()
c.connect("broker.mqtty.com", 8884)
```
