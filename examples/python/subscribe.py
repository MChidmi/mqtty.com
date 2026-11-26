"""Print every message under home/. pip install paho-mqtt
Docs: docs/python.md in the mqtty.com repository"""
import os
import paho.mqtt.client as mqtt


def on_connect(client, userdata, flags, reason_code, properties):
    print("connected:", reason_code)
    client.subscribe("home/#")  # here, so it comes back after a reconnect


def on_message(client, userdata, msg):
    print(msg.topic, msg.payload.decode(errors="replace"))


c = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="pi-listener")
c.username_pw_set(os.environ["MQTTY_USER"], os.environ["MQTTY_PASS"])
c.tls_set()
c.on_connect = on_connect
c.on_message = on_message
c.connect("broker.mqtty.com", 8883)
c.loop_forever()
