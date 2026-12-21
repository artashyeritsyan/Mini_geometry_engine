import { createInterface } from 'node:readline';
import { WsClient } from './wsClient.js';

const client = new WsClient();
client.on('*', (message) => {
  if (message?.type === 'ok') {
    console.log(`OK (id ${message.id}):`, message.description);
  } else if (message?.type === 'error') {
    console.error(message.code ? `Error [${message.code}]:` : 'Error:', message.reason);

    if (message.command !== undefined) {
      console.error('  in', JSON.stringify(message.command));
    }
  } else {
    console.log('Received:', JSON.stringify(message));
  }
});

try {
  await client.connect(process.env.WS_URL ?? 'ws://127.0.0.1:8080');
} catch (error) {
  console.error('Cannot connect to the server:', error.message);
  process.exit(1);
}

try {
  client.send({ type: 'ping' });
  for (const path of process.argv.slice(2)) {
    await client.sendFile(path);
  }
} catch (error) {
  console.error('Not sent:', error.message);
  client.close();
  process.exit(1);
}

console.log(`Type a line and press Enter to send it. Ctrl+D quits.
  [0, 1, [1, 2, 0]]                         sends JSON (a command)
  file example.json                          sends a .json file
  anything else                              sends a text message`);

for await (const line of createInterface({ input: process.stdin })) {
  const text = line.trim();
  if (!text) continue;
  try {
    if (text.startsWith('file ')) {
      await client.sendFile(text.slice('file '.length).trim());
    } else if (text.startsWith('{') || text.startsWith('[')) {
      client.sendJson(text);
    } else {
      client.send({ type: 'text', text });
    }
  } catch (error) {
    console.error('Not sent:', error.message);
  }
}
client.close();
