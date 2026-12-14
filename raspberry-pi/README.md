# Raspberry Pi + Camly

`doormat_watch.py` takes a picture with the camera module every five minutes, asks a saved
Camly agent about it, and switches a relay on GPIO 17 after two yes in a row.

```bash
sudo apt install -y rpicam-apps python3-gpiozero
pip install git+https://github.com/o-messai/camly-python
export CAMLY_API_KEY=cmly_sk_test_...   # a Run only key
export CAMLY_AGENT=agt_...              # your agent, from the console
python3 doormat_watch.py
```

`CAMLY_EVERY` sets the seconds between pictures, `CAMLY_DEVICE` names the board. Without GPIO
(on a laptop) it just prints the answers.
