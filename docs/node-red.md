# Node-RED with MQTTY.com

The standard **mqtt in** / **mqtt out** nodes. Broker configuration:

| Tab | Field | Value |
|---|---|---|
| Connection | Server / port | `broker.mqtty.com` / `8883` |
| Connection | Use TLS | On, **Verify server certificate** on (default CAs) |
| Connection | Protocol | MQTT V5 or V3.1.1 |
| Connection | Client ID | Fixed, like `node-red` |
| Security | Username / password | A [credential](getting-started.md#credentials); [**Full access**](topics-and-access.md#credential-access) if it reads and controls |

WebSockets: server `wss://broker.mqtty.com:8884/mqtt`.
