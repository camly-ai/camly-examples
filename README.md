# Camly examples

Give a camera, a board or a script eyes: send a picture, ask a question in plain words,
get a structured answer back. These examples use the [Camly API](https://camly.ai/api).

| Folder | What it does |
|---|---|
| [`quickstart/`](quickstart) | One question about one picture, in curl, Python and JavaScript |
| [`raspberry-pi/`](raspberry-pi) | A Pi with its camera module checks a scene every five minutes and switches a relay |
| [`esp32-cam/`](esp32-cam) | An AI-Thinker ESP32-CAM sends a picture every five minutes and lights its LED on a yes |
| [`webhooks/`](webhooks) | Receive incidents from a monitor, with the signature checked (Python and Node) |

## Start in two minutes

1. Sign up at [platform.camly.ai](https://platform.camly.ai). Every new organisation gets
   €5 of trial credit, no card.
2. Create a key on the Keys page. A `cmly_sk_test_...` key answers without charging, while you build.
3. Run the quick start:

```bash
export CAMLY_API_KEY=cmly_sk_test_...
sh quickstart/check.sh exit.jpg
```

```json
{"id": "run_...", "type": "event", "result": {"flagged": true, "confidence": 0.93,
 "description": "Two pallets stand in front of the fire exit door."}, "...": "..."}
```

## Libraries

- Python: `pip install git+https://github.com/o-messai/camly-python`
- JavaScript: `npm install github:o-messai/camly-js`

Both have no dependencies, retry rate limits, and check webhook signatures.

## Good habits

- Ask one clear question per agent ("Is there a parcel on the doormat?"), and act on two
  yes in a row rather than one.
- Give a board a **Run only** key: it can send pictures, nothing else.
- Send the same `Idempotency-Key` when you retry: a picture is never charged twice.
- Never turn TLS checks off on a device to save time: the key would go to whoever answers.

## Links

- Docs: https://platform.camly.ai/docs
- Guides on the blog: https://blog.camly.ai/en/
- Contact: contact@camly.ai

MIT licence.
