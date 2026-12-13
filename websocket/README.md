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

Needs Node.js 18+. Start the server first, then in another terminal:

```sh
cd websocket/client
npm install
node client.js                  # or: node client.js example.json
```

Files named on the command line are sent when the client connects. Then type a
line and press Enter:

| You type | What is sent |
| --- | --- |
| `{"action":0,"type":1,"position":[1,2,0]}` | that JSON, as it is |
| `file example.json` | the contents of the file (paths are relative to where you started the client) |
| anything else, e.g. `hello` | a text message, `{"type":"text","text":"hello"}` |

If the connection drops, the client reconnects after one second. Messages sent
while it is disconnected are not queued: `send()` throws. To connect to another
address, set `WS_URL`, e.g. `WS_URL=ws://127.0.0.1:9000 node client.js`.

## Commands

A command is a JSON object. A file can hold one command, or a list `[ ... ]` of
commands that are handled in order. The parser is in `Source/Parser/CommandParser.cpp`.

| Field | Value |
| --- | --- |
| `action` | `0` Add, `1` Update, `2` Remove |
| `type` | `0` Plane, `1` Point, `2` Line, `3` Circle |
| `position` | `[x, y, z]` or `{"x": 1, "y": 2, "z": 0}`. Not needed for Remove |

Each type also needs its own fields (not needed for Remove):

| Type | Extra fields |
| --- | --- |
| Plane | `size` (greater than 0), `direction`: `0` Front, `1` Back, `2` Right, `3` Left, `4` Top, `5` Bottom |
| Point | none |
| Line | `end`: `[x, y, z]` |
| Circle | `diameter` (greater than 0) |

Numbers may also be written as strings, e.g. `"action": "0"`. Other fields are ignored.

Example, adding a circle:

```json
{ "action": 0, "type": 3, "position": [1, 1, 0], "diameter": 4 }
```

The server replies with what it understood, or with the reason the command is invalid:

```json
{"action":"Add","object":"Circle","position":[1,1,0],"diameter":4,"type":"parsed"}
{"type":"error","reason":"missing \"end\"","command":{...}}
```

## Other messages

| Sent by | Message | When |
| --- | --- | --- |
| Server | `{"type":"welcome"}` | A client connects |
| Client | `{"type":"ping"}` | Any time; the server replies `{"type":"pong"}` |
| Client | `{"type":"text","text":"hello"}` | Any time; the server prints it and replies `{"type":"echo","text":"hello"}` |
| Server | `{"type":"error","reason":"..."}` | A message was invalid JSON, or not a command, text or ping |
