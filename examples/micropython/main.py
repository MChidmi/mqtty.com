# MicroPython (ESP32, Raspberry Pi Pico W) + MQTTY.com over TLS.
# Docs: docs/micropython.md in the mqtty.com repository
# Install the client once: import mip; mip.install("umqtt.simple")
import time, network, ssl
from umqtt.simple import MQTTClient

WIFI_SSID, WIFI_PASS = "your-wifi", "your-wifi-password"
MQTT_USER, MQTT_PASS = "mq-xxxxxxxxxx", "your-credential-password"
CLIENT_ID = "pico-garden"   # fixed and unique per device

wlan = network.WLAN(network.STA_IF)
wlan.active(True)
wlan.connect(WIFI_SSID, WIFI_PASS)
while not wlan.isconnected():
    time.sleep(0.5)

ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_CLIENT)  # MicroPython 1.23+; older: ssl=True, ssl_params={...}
ctx.verify_mode = ssl.CERT_NONE                # encrypted, no certificate check (see the docs)

def on_message(topic, msg):
    print(topic, msg)

c = MQTTClient(CLIENT_ID, "broker.mqtty.com", port=8883, user=MQTT_USER,
               password=MQTT_PASS, keepalive=60, ssl=ctx)
c.set_callback(on_message)
c.connect()
c.subscribe(b"garden/valve")

last = 0
while True:
    c.check_msg()
    if time.time() - last >= 30:
        last = time.time()
        c.publish(b"garden/uptime", str(time.ticks_ms() // 1000).encode())
    time.sleep(0.2)
