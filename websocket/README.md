# WebSocket server and client

The main C++ program (built with CMake in the project root) is a WebSocket server. This
folder holds the Node.js client that connects to it. They exchange JSON messages,
and either side can send at any time.

## Server

Install nlohmann/json (`sudo apt install nlohmann-json3-dev`), then run once, to install Boost.Beast into `third_party/boost`
(Ubuntu's packaged Boost is too old):

```sh
./scripts/install_boost.sh
```

Then, from the project root:

```sh
cmake -B build
cmake --build build -j8
./main
```

It listens on `ws://127.0.0.1:8080`, and Ctrl+C stops it. Only programs on the same
machine can connect, because there is no authentication. The networking code is
in `Source/Network/`, and `Source/Controller.cpp` decides how to answer each message.

## Client

The server accepts one client at a time, including during the WebSocket handshake. It closes additional connections before the handshake completes. After disconnecting, the next client continues with the same drawing.

Needs Node.js 18+. Start the server first, then in another terminal:

```sh
cd websocket/client
npm install
node client.js                  # or: node client.js testAdd.json
```

Files named on the command line are sent when the client connects. Then type a
line and press Enter:

| You type | What is sent |
| --- | --- |
| `[0,1,[1,2,0]]` | that JSON, as it is |
| `file example.json` | the contents of the file (paths are relative to where you started the client) |
| anything else, e.g. `hello` | a text message, `{"type":"text","text":"hello"}` |

If the connection drops, the client reconnects after one second. Messages sent
while it is disconnected are not queued: `send()` throws. To connect to another
address, set `WS_URL`, e.g. `WS_URL=ws://127.0.0.1:9000 node client.js`.

## Commands

A geometry command is an array. A file can contain a single command or a nonempty
array of commands. Commands run in order and each receives its own reply.
See the [command reference](../README.md#usage) for the full format and numeric rules.

| Operation | Example |
| --- | --- |
| Add a Front plane | `[0,0,[0,0,0],100,0]` |
| Add a point | `[0,1,[1,2,0]]` |
| Add a line | `[0,2,[0,0,0],[3,4,0]]` |
| Add a circle | `[0,3,[1,1,0],4]` |
| Update circle 4 | `[1,3,4,[2,2,0],8]` |
| Remove point 2 | `[2,2]` |
| Deactivate the current plane | `[3]` |
| Activate plane 1 | `[4,1]` |

The examples assume a fresh server. Plane size must satisfy `1 < size <= 10000`.
Use integers or digit strings for actions, types, directions and IDs.
The interactive client and file loader preserve numeric syntax. When using
`WsClient` programmatically, use `sendJson(text)` to send original JSON text.

Example success reply

```json
{"type":"ok","id":4,"description":"Add Circle at (1, 1, 0), radius 4"}
```

Example error reply

```json
{"type":"error","code":"NoActivePlane","reason":"No active plane","command":[3]}
```

## Other messages

| Sent by | Message | When |
| --- | --- | --- |
| Server | `{"type":"welcome"}` | A client connects |
| Client | `{"type":"ping"}` | Any time; the server replies `{"type":"pong"}` |
| Client | `{"type":"text","text":"hello"}` | Any time; the server replies `{"type":"echo","text":"hello"}` |
| Server | `{"type":"error","reason":"..."}` | A message was invalid JSON, or not a command, text or ping |
