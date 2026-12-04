# WebSocket server and client

A C++ server (Boost.Beast) and a Node.js client that exchange JSON messages.
Either side can send at any time.

## Server

Needs CMake 3.16+ and a C++17 compiler on Linux. If Boost 1.75+ isn't installed,
the first build downloads it.

```sh
cd server
cmake -S . -B build
cmake --build build
./build/server
```

It listens on `ws://127.0.0.1:8080`, and Ctrl+C stops it. Only programs on the same
machine can connect, because there is no authentication. To change that, edit the
address in the `WebSocketServer` constructor.

## Client

Needs Node.js 18+. Start the server first, then in another terminal:

```sh
cd client
npm install
node client.js
```

Type a JSON message and press Enter to send it, for example `{"type":"ping"}`.

If the connection drops, the client reconnects after one second. Messages sent
while it is disconnected are not queued: `send()` throws.

## Message format

Each WebSocket message is one JSON value, normally an object with a `type` field.

| Sent by | Message | When |
| --- | --- | --- |
| Server | `{"type":"welcome"}` | A client connects |
| Server | `{"type":"pong"}` | In reply to a `ping` |
| Server | `{"type":"tick","time":1796306590}` | Every 5 seconds, to all clients (`time` is Unix seconds) |
| Server | `{"type":"error","reason":"..."}` | A message was invalid JSON or could not be handled |
| Client | `{"type":"ping"}` | Any time |

The server prints every valid message it receives, whatever its type.
