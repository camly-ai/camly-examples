// Leave a camera watching: Camly checks it, opens an incident when the answer holds over two
// pictures, closes it when it clears, and calls your webhook each time with the evidence picture.
// With a test key the camera is simulated and you move its clock yourself. Its script is
// 2 clear pictures, 4 flagged, then 2 clear: one incident opens, then closes.
//   npm install camly-ai
//   CAMLY_API_KEY=cmly_sk_test_... node monitor.mjs                                  # the incident prints here
//   CAMLY_API_KEY=cmly_sk_test_... node monitor.mjs https://your-app.example/camly   # and goes to your webhook
import { writeFile } from 'node:fs/promises';
import { Camly } from 'camly-ai';

const camly = new Camly();
if (process.argv[2]) {
  const endpoint = await camly.webhookEndpoints.create(process.argv[2]);
  console.log('webhook secret (shown once, for CAMLY_WEBHOOK_SECRET):', endpoint.secret);
}

const camera = await camly.cameras.create('Loading bay (simulated)', { source: 'simulated' });
const agent = await camly.agents.create('Fire exit', { type: 'event', question: 'Is the marked fire exit blocked?' });
const monitor = await camly.monitors.create('Fire exit, loading bay', camera.id, agent.id);
console.log('monitor', monitor.id, monitor.status);

// A real camera sends its own pictures (the Camly Bridge, an upload URL, or cameras.sendFrame
// from your script). Here the simulated camera takes its 8 pictures at once.
const { data: ticks } = await camly.request('POST', `/v1/cameras/${camera.id}/simulate`, { json: { ticks: 8 } });
console.log('pictures:', ticks.map((t) => (t.flagged_by_script ? 'flagged' : 'clear')).join(' '));

const { data: incidents } = await camly.incidents.list({ monitor: monitor.id });
for (const incident of incidents) {
  console.log(`incident ${incident.status}: ${incident.description} `
    + `(peak ${incident.peak_confidence}, opened ${incident.started}, closed ${incident.closed})`);
  await writeFile(`${incident.id}.jpg`, Buffer.from(await camly.incidents.evidence(incident.id)));   // the moment, as evidence
}

await camly.monitors.pause(monitor.id);   // test monitors also pause by themselves after 7 idle days
