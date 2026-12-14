#!/bin/sh
# One question about one picture, with curl. Set CAMLY_API_KEY first (platform.camly.ai, Keys).
curl https://api.camly.ai/v1/runs \
  -H "Authorization: Bearer $CAMLY_API_KEY" \
  -F 'config={"type":"event","question":"Is the marked fire exit blocked?"}' \
  -F image=@"${1:-exit.jpg}"
