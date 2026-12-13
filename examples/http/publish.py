"""Publish over the MQTTY.com HTTP API, no MQTT library needed. Python 3 standard library only.
Docs: docs/http-api.md in the mqtty.com repository"""
import os
import urllib.request

req = urllib.request.Request(
    "https://mqtty.com/api/v1/publish/home/temp",
    data=b"21.4",
    headers={"Authorization": "Bearer " + os.environ["MQTTY_TOKEN"]},
    method="POST",
)
with urllib.request.urlopen(req, timeout=10) as res:
    print(res.status, res.read().decode())
