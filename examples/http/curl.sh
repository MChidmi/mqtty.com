#!/bin/sh
# The MQTTY.com HTTP API with curl. Docs: docs/http-api.md in the mqtty.com repository
TOKEN="mqh_YOUR_TOKEN"   # Dashboard → Credentials → HTTP tokens

# POST, the token in a header
curl -H "Authorization: Bearer $TOKEN" -d 21.4 https://mqtty.com/api/v1/publish/home/temp

# keep it as the topic's last value
curl -H "Authorization: Bearer $TOKEN" -d on "https://mqtty.com/api/v1/publish/home/led?retain=1"

# GET, the token in the address (for anything that can only call a URL)
curl "https://mqtty.com/api/v1/$TOKEN/publish/home/door?message=open"
