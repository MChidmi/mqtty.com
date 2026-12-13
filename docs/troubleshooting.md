# Troubleshooting

## The device doesn't connect

| Symptom | Likely cause | Fix |
|---|---|---|
| TLS or network error (PubSubClient `-2`) | Port, root certificate, clock | `8883`, ISRG Root X1, NTP on ESP8266 |
| Bad username or password / not authorized (`4`, `5`) | Wrong, deleted or paused credential; blocked device | Re-copy; check **Credentials** and **Devices** |
| Server unavailable / quota exceeded (`3`) | All device slots in use, or too many connects a minute | Free a slot; fixed client IDs |
| Drops every few seconds | Two clients, one client ID | Unique IDs |
| Cut off after connecting | A [rule](https://mqtty.com/docs/rules/) was broken | The dashboard's bell names it |

## Messages don't arrive

- **Outside the [prefix](topics-and-access.md#credential-access):** refused, shown with ⊘ in **Messages**.
- **Over the [rate or size limit](https://mqtty.com/docs/rules/#oversized-messages):** dropped or refused; the bell says so.
- **Not [retained](topics-and-access.md#retained-messages):** subscribers only get what arrives after they subscribe.
- **Deep sleep:** QoS 0 is missed. Use QoS 1, a persistent session and a fixed client ID.

## Blocked devices

Repeated violations time a device out, longer each time. Its card under **Devices** gives the reason and a **Resume** button. Details: [Rules and timeouts](https://mqtty.com/docs/rules/).

Still stuck? [support@mqtty.com](mailto:support@mqtty.com).
