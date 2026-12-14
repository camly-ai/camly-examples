"""Leave a camera watching: Camly checks it, opens an incident when the answer holds over two
pictures, closes it when it clears, and calls your webhook each time with the evidence picture.

With a test key the camera is simulated and you move its clock yourself. Its script is
2 clear pictures, 4 flagged, then 2 clear: one incident opens, then closes.

    pip install camly
    export CAMLY_API_KEY=cmly_sk_test_...
    python monitor.py                                    # the incident prints here
    python monitor.py https://your-app.example/camly     # and goes to your webhook (see ../webhooks)
"""
import sys

from camly import Camly

camly = Camly()
if len(sys.argv) > 1:
    endpoint = camly.webhook_endpoints.create(sys.argv[1])
    print("webhook secret (shown once, for CAMLY_WEBHOOK_SECRET):", endpoint["secret"])

camera = camly.cameras.create("Loading bay (simulated)", source="simulated")
agent = camly.agents.create("Fire exit", {"type": "event", "question": "Is the marked fire exit blocked?"})
monitor = camly.monitors.create("Fire exit, loading bay", camera=camera["id"], agent=agent["id"])
print("monitor", monitor["id"], monitor["status"])

# A real camera sends its own pictures (the Camly Bridge, an upload URL, or cameras.send_frame
# from your script). Here the simulated camera takes its 8 pictures at once.
ticks = camly.request("POST", f"/v1/cameras/{camera['id']}/simulate", json={"ticks": 8})["data"]
print("pictures:", " ".join("flagged" if t["flagged_by_script"] else "clear" for t in ticks))

for incident in camly.incidents.list(monitor=monitor["id"])["data"]:
    print(f"incident {incident['status']}: {incident['description']} "
          f"(peak {incident['peak_confidence']}, opened {incident['started']}, closed {incident['closed']})")
    with open(f"{incident['id']}.jpg", "wb") as f:
        f.write(camly.incidents.evidence(incident["id"]))     # the moment, as evidence

camly.monitors.pause(monitor["id"])      # test monitors also pause by themselves after 7 idle days
