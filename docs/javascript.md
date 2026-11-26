# Node.js and the browser (MQTT.js)

```sh
npm install mqtt
```

The examples are in [`examples/nodejs`](../examples/nodejs) and [`examples/browser`](../examples/browser).

## Node.js, over TLS

```js
import mqtt from "mqtt";

const client = mqtt.connect("mqtts://broker.mqtty.com:8883", {
  clientId: "node-backend",
  username: "mq-xxxxxxxxxx",
  password: process.env.MQTTY_PASS,
});

client.on("connect", () => {
  client.subscribe("home/#");
  client.publish("home/node/status", "online", { retain: true });
});
client.on("message", (topic, payload) => console.log(topic, payload.toString()));
```

## In a web page, over secure WebSockets

```html
<script src="https://unpkg.com/mqtt@5.10.1/dist/mqtt.min.js"></script>
<script>
  const client = mqtt.connect("wss://broker.mqtty.com:8884/mqtt", {
    clientId: "web-" + Math.random().toString(16).slice(2, 8),
    username: "mq-xxxxxxxxxx",
    password: "READ_ONLY_PASSWORD",
  });
  client.on("connect", () => client.subscribe("home/#"));
  client.on("message", (topic, payload) => console.log(topic, payload.toString()));
</script>
```

A password in a web page can be read by anyone who opens it. Give such a page its own **Read only** credential, or one limited to a prefix.

To send from a page without MQTT, the [HTTP API](http-api.md) accepts requests from any web page.
