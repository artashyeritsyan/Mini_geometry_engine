import { createInterface } from 'node:readline';
import { WsClient } from './wsClient.js';

const client = new WsClient();
client.on('*', (message) => console.log('Received:', JSON.stringify(message)));

await client.connect('ws://127.0.0.1:8080');
client.send({ type: 'ping' });
await client.sendFile(new URL('example.json', import.meta.url));

console.log('Type a JSON message and press Enter to send it. Ctrl+D quits.');
for await (const line of createInterface({ input: process.stdin })) {
  if (!line.trim()) continue;
  try {
    client.send(JSON.parse(line));
  } catch (error) {
    console.error('Not sent:', error.message);
  }
}
client.close();
