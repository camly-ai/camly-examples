"""One question about one picture.

    pip install git+https://github.com/o-messai/camly-python
    export CAMLY_API_KEY=cmly_sk_test_...
    python check.py exit.jpg "Is the marked fire exit blocked?"
"""
import sys

from camly import Camly

image = sys.argv[1] if len(sys.argv) > 1 else "exit.jpg"
question = sys.argv[2] if len(sys.argv) > 2 else "Is the marked fire exit blocked?"

run = Camly().check(image, question)
result = run["result"]
print("yes" if result["flagged"] else "no", "-", result.get("description") or "")
