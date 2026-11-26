# Troubleshooting

## The device doesn't connect

| Symptom | Likely cause | Fix |
|---|---|---|
| TLS or network error (PubSubClient `state() = -2`) | Wrong port, missing or wrong root certificate, clock not set | Port `8883`, certificate ISRG Root X1, set the clock with NTP on ESP8266 |
| "Bad username or password" / "not authorized" (`4`, `5`) | Wrong credentials, a deleted credential, a paused credential, or a blocked device | Copy the username and password again; check **Credentials** and **Devices** in the dashboard |
| "Server unavailable" / "quota exceeded" (`3`) | All device slots of the account are in use, or too many connections a minute | Disconnect a device; give each device a fixed client ID |
| It connects, then drops every few seconds | Two devices with the same client ID | Give every device its own client ID |
| It connects, then is cut off | It broke a rule (an oversized or malformed message, unacknowledged QoS messages, too many retained topics) | The dashboard's bell says what happened |

## Messages don't arrive

- **Wrong topic**: the dashboard's **Messages** view shows refused messages with ⊘ and the reason, usually a topic outside the credential's prefix.
- **Too fast**: the flood guard drops messages over the rate limit; the bell says so.
- **Too big**: messages over the size limit are refused.
- **Subscribed too late**: a subscriber only gets messages sent after it subscribed, unless the message is retained.
- **QoS 0 and sleep**: a board in deep sleep misses QoS 0 messages. Use QoS 1 with a persistent session (clean session off) and a fixed client ID.

## Blocked devices

A device that keeps breaking the rules (a reconnect loop every second or two, oversized or malformed messages) is blocked for a while, longer each time. Its card under **Devices** says why and has a button to lift the block once the code is fixed. The rules are in the [Terms of Service](https://mqtty.com/terms/).

Still stuck? Write to [support@mqtty.com](mailto:support@mqtty.com).
