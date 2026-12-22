import assert from "node:assert/strict";
import { spawn } from 'node:child_process';
import { readFileSync, readdirSync } from 'node:fs';
import { createInterface } from 'node:readline';
import WebSocket from 'ws';

function expectedSuccess(command, id) {
  const [action, object] = command;
  if (Array.isArray(id)) return { status: 'ok', action: 'remove', ids: id };
  const reply = { status: 'ok', id, action: ['add', 'update', 'remove', 'deactivate', 'activate'][action] };
  if (action !== 0 && action !== 1) return reply;

  reply.type = ['plane', 'point', 'line', 'circle'][object];
  const [position, parameter, direction] = command.slice(action === 0 ? 2 : 3);
  reply.position = position;
  if (object === 0) {
    reply.size = parameter;
    reply.direction = ['front', 'back', 'right', 'left', 'top', 'bottom'][direction];
  }
  if (object === 2) reply.end = parameter;
  if (object === 3) reply.radius = parameter;
  return reply;
}

function run(input, commands) {
  return new Promise((resolve, reject) => {
    const server = spawn(process.argv[2], [], { stdio: ['ignore', 'ignore', 'pipe'] });
    let socket;
    const replies = [];
    const timeout = setTimeout(() => finish(new Error('Timeout')), 5000);
    let finished = false;
    let shutdown;
    function finish(error) {
      if (finished) return;
      finished = true;
      clearTimeout(timeout);
      socket?.terminate();
      if (error) {
        server.kill();
        reject(error);
        return;
      }
      // Wait for the server to flush gcov counters on normal shutdown.
      shutdown = setTimeout(() => server.kill('SIGKILL'), 5000);
      server.kill();
    }
    server.on('error', finish);
    server.once('exit', (code, signal) => {
      clearTimeout(shutdown);
      if (!finished) finish(new Error(`Server exited (${signal ?? code})`));
      else if (code === 0) resolve(replies);
      else reject(new Error(`Server shutdown failed (${signal ?? code})`));
    });
    createInterface({ input: server.stderr }).on('line', line => {
      const match = line.match(/^Server listening on (127\.0\.0\.1:\d+)$/);
      if (!match) return;
      socket = new WebSocket('ws://' + match[1]);
      socket.on('error', finish);
      socket.on('close', () => finish(new Error('Disconnected')));
      socket.on('message', data => {
        try {
          const reply = JSON.parse(data);
          if (reply.status === 'welcome') {
            socket.send(input);
            socket.send('{"type":"ping"}');
          } else if (reply.status === 'pong') {
            finish();
          } else if (reply.status === 'ok') {
            replies.push(reply);
          } else if (reply.status === 'error' && reply.code) {
            const command = commands[replies.length];
            if (command?.[0] === 2) {
              assert.deepStrictEqual(reply.command, command);
              assert.ok(typeof reply.reason === 'string' && reply.reason.length > 0);
            }
            replies.push(reply.code);
          } else {
            throw new Error('Unexpected response ' + data);
          }
        } catch (error) {
          finish(error);
        }
      });
    });
  });
}

const files = readdirSync('tests', { recursive: true }).filter(f => f.endsWith('.json')).sort();
if (!files.length) throw new Error('No WebSocket tests found');
const expected = JSON.parse(readFileSync('expected.json', 'utf8'));
let failed = 0;
for (const file of files) {
  try {
    const input = readFileSync('tests/' + file, 'utf8');
    const parsed = JSON.parse(input);
    const commands = Array.isArray(parsed[0]) ? parsed : [parsed];
    const count = commands.length;
    const wanted = expected[file];
    if (wanted?.length !== count) throw new Error(`Provide ${count} results in expected.json`);
    const actual = await run(input, commands);
    if (actual.length !== count) throw new Error(`Expected ${count} replies, got ${actual.length}`);
    wanted.forEach((value, i) => {
      const expectedReply = typeof value === 'number' || Array.isArray(value) ? expectedSuccess(commands[i], value) : value;
      try {
        assert.deepStrictEqual(actual[i], expectedReply);
      } catch (error) {
        throw new Error(`Command ${i + 1} ${JSON.stringify(commands[i])}: ${error.message}`);
      }
    });
    console.log('PASS', file, `(commands: ${count})`);
  } catch (error) {
    console.error('FAIL', file, error.message);
    failed++;
  }
}
console.log(`${files.length - failed}/${files.length} WebSocket scenarios passed`);
if (failed) process.exitCode = 1;
