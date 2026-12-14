# ESP32-CAM + Camly

An AI-Thinker ESP32-CAM takes a picture every five minutes, sends it to a saved Camly agent,
and lights its white LED while the answer is yes.

1. Arduino IDE: install the **esp32** boards package (Espressif) and the **ArduinoJson 7** library.
   Board: *AI Thinker ESP32-CAM*.
2. In the console, create an agent (for example *"Is there a parcel on the doormat?"*) and a
   **Run only** key. Use a test key (`cmly_sk_test_...`) while you build.
3. Open `camly_esp32cam/camly_esp32cam.ino`, fill in `WIFI_SSID`, `WIFI_PASS`, `API_KEY` and
   `AGENT_ID`, and upload.

The sketch checks the server's certificate against GTS Root R1 (Google Trust Services, valid
until 2036), the root of `api.camly.ai`. Do not replace that check with `setInsecure()`: the key
would travel to whoever answers.

It retries only what can succeed (no connection, 429, 5xx), with the same `Idempotency-Key`,
so a picture is never charged twice; on 401/402/403/404/422 it stops and says why.

Step-by-step guide: https://blog.camly.ai/en/
