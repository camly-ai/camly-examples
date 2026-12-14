// Receive Camly webhooks with node:http only, and check each signature.
//   npm install github:o-messai/camly-js
//   CAMLY_WEBHOOK_SECRET=whsec_... node receiver.mjs    (listens on :8080; put it behind HTTPS)
import { createServer } from 'node:http';
import { verifyWebhook } from 'camly';

const secret = process.env.CAMLY_WEBHOOK_SECRET;

createServer((req, res) => {
  const chunks = [];
  req.on('data', (c) => chunks.push(c));
  req.on('end', () => {
    try {
      const event = verifyWebhook(Buffer.concat(chunks), req.headers['camly-signature'], secret);
      console.log(event.type, event.id); // incident.opened, incident.updated, incident.closed
      res.writeHead(200).end();
    } catch (e) {
      res.writeHead(400).end(e.message);
    }
  });
}).listen(Number(process.env.PORT ?? 8080));
