"""Ask a camera about the past: search hours of its archive with one question.

A look-back runs on a camera behind the Camly Bridge with its archive on: the pictures stay
on site, and only the ones Camly checks leave. To try it without a camera, a test key
(cmly_sk_test_...) makes a simulated one, which answers at once.

    pip install camly
    export CAMLY_API_KEY=cmly_sk_test_...
    python lookback.py                  # a simulated camera
    python lookback.py cam_...          # one of your Bridge cameras: the last 6 hours
"""
import sys
from datetime import datetime, timedelta, timezone

from camly import Camly

QUESTION = "Did a delivery van stop at the gate?"


def iso(t):
    return t.strftime("%Y-%m-%dT%H:%M:%SZ")


camly = Camly()
camera = sys.argv[1] if len(sys.argv) > 1 else camly.cameras.create("Gate (simulated)", source="simulated")["id"]
end = datetime.now(timezone.utc)
start = end - timedelta(hours=6)

# results="best": check the whole window and keep the top matches.
# Leave it out to stop at the first match, which is quicker.
lb = camly.cameras.lookback(camera, iso(start), iso(end), results="best", top=3,
                            config={"type": "event", "question": QUESTION})
lb = camly.lookbacks.wait(lb["id"])

print(f"{lb['status']}: {lb['pictures_checked']} pictures checked between {lb['from']} and {lb['to']}")
for m in lb.get("matches") or []:
    print(f"  {m['captured']}  {m['confidence']}  {m['result'].get('description') or ''}")

if lb["status"] == "found":
    with open("lookback.jpg", "wb") as f:      # the best match, for your report or your customer
        f.write(camly.lookbacks.picture(lb["id"]))
    print("picture saved: lookback.jpg")
