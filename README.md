# Camly examples

Camly turns cameras into agents you program in plain words. Ask a camera what happened in
the last hours, leave it watching and get called back with the evidence when it happens,
or ask one question about one picture. These examples use the [Camly API](https://camly.ai/api).

| Folder | What it does |
|---|---|
| [`lookback/`](lookback) | Search a camera's past hours with one question: the best matches, with their pictures |
| [`monitor/`](monitor) | Leave a camera watching: incidents open and close by themselves, with the evidence picture |
| [`webhooks/`](webhooks) | Receive those incidents on your server, with the signature checked (Python and Node) |
| [`quickstart/`](quickstart) | One question about one picture, in curl, Python and JavaScript |
| [`raspberry-pi/`](raspberry-pi) | A Pi with its camera module checks a scene every five minutes and switches a relay |
| [`esp32-cam/`](esp32-cam) | An AI-Thinker ESP32-CAM sends a picture every five minutes and lights its LED on a yes |

## Start in two minutes

1. Sign up at [platform.camly.ai](https://platform.camly.ai). Every new organisation gets
   €5 of trial credit, no card.
2. Create a key on the Keys page. A `cmly_sk_test_...` key answers without charging, and gives
   you simulated cameras, so the look-back and monitor examples run with no camera at all.
3. Leave a camera watching:

```bash
pip install camly
export CAMLY_API_KEY=cmly_sk_test_...
python monitor/monitor.py
```

```text
monitor mon_... active
pictures: clear clear flagged flagged flagged flagged clear clear
incident closed: Test mode: deterministic answer, no model was called. (peak ..., opened ..., closed ...)
```

A test key answers from a script and calls no model. A live key (`cmly_sk_live_...`) gives the
real answer, such as "Two pallets stand in front of the fire exit door."

4. Ask a camera about the past: `python lookback/lookback.py`, or with one of your cameras
   behind the [Camly Bridge](https://camly.ai/download): `python lookback/lookback.py cam_...`.

## Libraries

- Python: `pip install camly`
- JavaScript: `npm install camly-ai`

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
