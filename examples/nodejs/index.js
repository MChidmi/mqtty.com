// Node.js + MQTTY.com with MQTT.js. npm install mqtt; MQTTY_USER=... MQTTY_PASS=... node index.js
// Docs: docs/javascript.md in the mqtty.com repository
import mqtt from "mqtt";

const client = mqtt.connect("mqtts://broker.mqtty.com:8883", {
  clientId: "node-example",
  username: process.env.MQTTY_USER,
  password: process.env.MQTTY_PASS,
  will: { topic: "home/node/status", payload: "offline", retain: true, qos: 1 },
});

client.on("connect", () => {
  console.log("connected");
  client.publish("home/node/status", "online", { retain: true, qos: 1 });
  client.subscribe("home/#");
  setInterval(() => client.publish("home/node/uptime", String(Math.round(process.uptime()))), 30000);
});
client.on("message", (topic, payload) => console.log(topic, payload.toString()));
client.on("error", (err) => console.error(err.message));
