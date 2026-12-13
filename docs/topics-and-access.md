# Topics, access and retained messages

## Private topic space

Each account has its own topic namespace. `home/kitchen/temp` in your account is invisible to every other account. No username prefix.

## Wildcards

`+` matches one level (`home/+/temp`), `#` everything below (`home/#`). Subscribe only.

## Credential access

| Access | Publish | Subscribe |
|---|---|---|
| Only its own topics (prefix `home/kitchen`) | `home/kitchen` and below | `home/kitchen` and below |
| Its own topics, and read everything | Its prefix | All your topics |
| Read only | Nothing | All your topics |
| Full access | Everything | Everything |

A publish outside the credential's access is refused and listed in the dashboard with ⊘ and the reason. A device that keeps doing it is [cut off](https://mqtty.com/docs/rules/#disallowed-topics). A refused subscription just receives nothing.

## Retained messages

Standard MQTT retain: the last value per topic, delivered on subscribe. Use it for state, not events. Clear one with an empty retained publish ([command line](command-line.md)), or under **Retained** in the dashboard.

## Last will

A message the broker publishes for a device when it drops off without disconnecting (power cut, crash, lost Wi-Fi). Your dashboard and other devices then see it as offline.

1. When connecting, give the broker the message to send: topic `home/kitchen/status`, message `offline`, retained.
2. Once connected, publish `online` to the same topic, retained.
3. Anything subscribed to `home/kitchen/status` always knows whether the device is up.

ESP32 with PubSubClient:

```cpp
// If this device drops off, the broker publishes "offline"
// to "home/kitchen/status" for it (retained).
mqtt.connect("esp32-kitchen", MQTT_USER, MQTT_PASS,
             "home/kitchen/status", 1, true, "offline");

// Connected: publish "online" to the same topic (retained),
// so new subscribers see it at once.
mqtt.publish("home/kitchen/status", "online", true);
```

## Conventions that work well

- One value per topic (`21.4`, `on`), or JSON when values belong together.
- Separate command and state: `home/kitchen/led` and `home/kitchen/led/state` (retained).
- No spaces, no leading `$`.
