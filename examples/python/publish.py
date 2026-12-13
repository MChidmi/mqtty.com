"""Publish one message to MQTTY.com. pip install paho-mqtt
Docs: docs/python.md in the mqtty.com repository"""
import os
import paho.mqtt.client as mqtt

c = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="pi-publisher")
c.username_pw_set(os.environ["MQTTY_USER"], os.environ["MQTTY_PASS"])
c.tls_set()
c.connect("broker.mqtty.com", 8883)
c.loop_start()
c.publish("home/pi/hello", "hello from Python", qos=1).wait_for_publish()
c.loop_stop()
c.disconnect()
