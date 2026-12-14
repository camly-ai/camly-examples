"""Raspberry Pi + camera module: a picture every five minutes, checked by a saved agent.

Lights a relay on GPIO 17 when the answer is yes twice in a row (one odd picture never
switches anything). Works with any agent: a parcel on the doormat, a full bin, an open gate.

    sudo apt install -y rpicam-apps python3-gpiozero
    pip install git+https://github.com/o-messai/camly-python
    export CAMLY_API_KEY=cmly_sk_test_...     # a Run only key; a test key while you build
    export CAMLY_AGENT=agt_...                # create the agent in the console or with camly.agents.create
    python3 doormat_watch.py
"""
import os
import subprocess
import time

from camly import Camly, CamlyError

AGENT = os.environ["CAMLY_AGENT"]
DEVICE = os.environ.get("CAMLY_DEVICE", "doormat")   # names this board in the Idempotency-Key
EVERY = int(os.environ.get("CAMLY_EVERY", "300"))     # seconds between pictures

try:
    from gpiozero import OutputDevice
    relay = OutputDevice(17)
except Exception:  # no GPIO (testing on a laptop): just print
    relay = None

camly = Camly()


def take_picture(path="/tmp/frame.jpg"):
    subprocess.run(["rpicam-still", "-n", "-t", "1000", "--width", "1280", "--height", "960", "-o", path],
                   check=True)
    return path


def main():
    n, yes_in_a_row = int(time.time()), 0
    while True:
        n += 1
        try:
            # The same Idempotency-Key on a retry: a picture is never charged twice.
            run = camly.runs.create(agent=AGENT, image=take_picture(), idempotency_key=f"{DEVICE}-{n}")
        except CamlyError as e:
            if e.status in (401, 402, 403, 404, 422):
                raise SystemExit(f"Camly answered {e.status} {e.code}: fix the key, the balance or the agent.")
            print("No answer this time:", e)
        else:
            flagged = run["result"]["flagged"]
            yes_in_a_row = yes_in_a_row + 1 if flagged else 0
            print(time.strftime("%H:%M"), "yes" if flagged else "no", run["result"].get("description") or "")
            if relay:
                relay.on() if yes_in_a_row >= 2 else relay.off()
        time.sleep(EVERY)


if __name__ == "__main__":
    main()
