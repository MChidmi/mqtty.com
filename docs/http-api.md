# HTTP API: publish without MQTT

For a device or script that can't speak MQTT, or only sends now and then: one HTTPS request publishes one message. Everything subscribed to that topic gets it.

The same reference, always current, is at [mqtty.com/docs/http/](https://mqtty.com/docs/http/).

## Tokens

In the [dashboard](https://mqtty.com/dashboard/), open **Credentials**, click **HTTP tokens** on a credential and make a token. It is shown once. A token starts with `mqh_`, sends with its credential's access, can be limited to one topic and those under it, and cannot connect over MQTT.

## Three ways to send

| Way | Request |
|---|---|
| POST, token in a header | `POST https://mqtty.com/api/v1/publish/<topic>` with `Authorization: Bearer mqh_…`; the body is the message |
| GET, token in a header | `GET https://mqtty.com/api/v1/publish/<topic>?message=…` |
| Token in the address | `GET https://mqtty.com/api/v1/mqh_…/publish/<topic>?message=…` (or `POST` with a body), for anything that can only call a URL |

- A GET without `?message=` sends nothing, so opening the address by mistake is safe.
- Add `retain=1` to keep the message as the topic's last value.
- Messages are published with QoS 0.

## Answers

| Status | Means |
|---|---|
| `200` | Sent: `{"ok":true,"retained":false}` |
| `400` | A bad topic, or a GET without `?message=` |
| `401` | No token, or a wrong one |
| `403` | The topic is outside the credential's access or the token's topic, or the credential or account is paused |
| `413` | The message is over the size limit |
| `429` | Too fast, or blocked for a while: wait the seconds in `Retry-After` |

## Examples

```sh
curl -H "Authorization: Bearer mqh_YOUR_TOKEN" -d 21.4 https://mqtty.com/api/v1/publish/home/temp
curl "https://mqtty.com/api/v1/mqh_YOUR_TOKEN/publish/home/door?message=open"
```

ESP32 (Arduino):

```cpp
WiFiClientSecure client;
client.setInsecure();   // encrypted, but no certificate check: use a CA bundle for devices you ship
HTTPClient http;
http.begin(client, "https://mqtty.com/api/v1/publish/home/temp");
http.addHeader("Authorization", "Bearer mqh_YOUR_TOKEN");
int code = http.POST("21.4");   // 200 = sent
http.end();
```

Home Assistant:

```yaml
rest_command:
  mqtty_publish:
    url: "https://mqtty.com/api/v1/publish/{{ topic }}"
    method: POST
    headers:
      Authorization: "Bearer mqh_YOUR_TOKEN"
    payload: "{{ message }}"
```

More in [`examples/http`](../examples/http).

## Keep tokens safe

- A token in an address ends up in logs and histories: use a token limited to one topic for that.
- Don't paste an address with a token into a chat app: link previews open it and send the message.
- If a token leaks, remove it and make a new one.

HTTP only sends. To receive, connect over MQTT.
