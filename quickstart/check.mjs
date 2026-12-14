// One question about one picture.
//   npm install github:o-messai/camly-js
//   CAMLY_API_KEY=cmly_sk_test_... node check.mjs exit.jpg "Is the marked fire exit blocked?"
import { Camly } from 'camly';

const [image = 'exit.jpg', question = 'Is the marked fire exit blocked?'] = process.argv.slice(2);
const run = await new Camly().check(image, question);
console.log(run.result.flagged ? 'yes' : 'no', '-', run.result.description ?? '');
