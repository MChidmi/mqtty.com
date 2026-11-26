# Node-RED with mqtty

1. Drag an **mqtt in** node onto the flow and open it. Next to **Server**, click the pencil to add a broker.
2. **Connection** tab:
   - Server: `broker.mqtty.com`, port `8883`
   - Check **Use TLS** and add a TLS configuration with **Verify server certificate** on (the default certificates are enough)
   - Protocol: MQTT V5 or V3.1.1
   - Client ID: a fixed one, like `node-red`
3. **Security** tab: the username and password of a credential (give Node-RED **Full access** if it both reads and controls devices).
4. Topic: `home/#` to receive everything under `home/`.

An **mqtt out** node uses the same broker configuration. Set **Retain** to true for state topics.

Over WebSockets instead: server `wss://broker.mqtty.com:8884/mqtt`.
