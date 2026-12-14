// Ask a camera about the past: search hours of its archive with one question.
// A look-back runs on a camera behind the Camly Bridge with its archive on. Without a camera,
// a test key (cmly_sk_test_...) makes a simulated one, which answers at once.
//   npm install camly-ai
//   CAMLY_API_KEY=cmly_sk_test_... node lookback.mjs            # a simulated camera
//   CAMLY_API_KEY=cmly_sk_live_... node lookback.mjs cam_...    # one of your Bridge cameras: the last 6 hours
import { writeFile } from 'node:fs/promises';
import { Camly } from 'camly-ai';

const QUESTION = 'Did a delivery van stop at the gate?';
const iso = (t) => t.toISOString().replace(/\.\d{3}Z$/, 'Z');

const camly = new Camly();
const camera = process.argv[2] ?? (await camly.cameras.create('Gate (simulated)', { source: 'simulated' })).id;
const end = new Date();
const start = new Date(end.getTime() - 6 * 3600_000);

// results: 'best' checks the whole window and keeps the top matches.
// Leave it out to stop at the first match, which is quicker.
const started = await camly.cameras.lookback(camera, iso(start), iso(end), {
  results: 'best', top: 3, config: { type: 'event', question: QUESTION },
});
const lb = await camly.lookbacks.wait(started.id);

console.log(`${lb.status}: ${lb.pictures_checked} pictures checked between ${lb.from} and ${lb.to}`);
for (const m of lb.matches ?? []) console.log(`  ${m.captured}  ${m.confidence}  ${m.result?.description ?? ''}`);

if (lb.status === 'found') {
  // The best match, for your report or your customer.
  await writeFile('lookback.jpg', Buffer.from(await camly.lookbacks.picture(lb.id)));
  console.log('picture saved: lookback.jpg');
}
