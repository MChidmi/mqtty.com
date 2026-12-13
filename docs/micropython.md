# MicroPython: ESP32 and Raspberry Pi Pico W

`umqtt.simple`, installed with `import mip; mip.install("umqtt.simple")`. Full script: [`examples/micropython`](../examples/micropython/main.py).

## MicroPython 1.23 and newer

```python
import ssl
from umqtt.simple import MQTTClient

ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_CLIENT)
ctx.verify_mode = ssl.CERT_NONE   # encrypted; see "Checking the certificate" below

c = MQTTClient("pico-garden", "broker.mqtty.com", port=8883,
               user="mq-xxxxxxxxxx", password="YOUR_PASS", keepalive=60, ssl=ctx)
c.connect()
c.publish(b"garden/soil", b"41")
```

## Older MicroPython

```python
c = MQTTClient("pico-garden", "broker.mqtty.com", port=8883,
               user="mq-xxxxxxxxxx", password="YOUR_PASS", keepalive=60,
               ssl=True, ssl_params={"server_hostname": "broker.mqtty.com"})
```

## Receiving

```python
def on_message(topic, msg):
    print(topic, msg)

c.set_callback(on_message)
c.subscribe(b"garden/valve")
while True:
    c.check_msg()      # or c.wait_msg() to block
```

## Checking the certificate

`CERT_NONE` encrypts without verifying the broker (the [certificate](esp32-arduino.md#certificate) is ISRG Root X1). To verify: `ctx.load_verify_locations(cadata=...)` with ISRG Root X1 in DER, `ctx.verify_mode = ssl.CERT_REQUIRED`, and set the clock first (`ntptime.settime()`).
