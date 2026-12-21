 # HVH mini engine

#   Setup

### Building the project

    cmake -B build
    cmake --build build -j$(nproc)

### Memory checking

Build with AddressSanitizer:

    cmake -S . -B build-asan -DHVH_ENABLE_ASAN=ON -DCMAKE_BUILD_TYPE=Debug
    cmake --build build-asan -j$(nproc)
    ./build-asan/main

For Valgrind, build with debug information and run the executable separately:

    cmake -S . -B build-valgrind -DHVH_ENABLE_VALGRIND=ON -DCMAKE_BUILD_TYPE=Debug
    cmake --build build-valgrind -j$(nproc)
    valgrind --leak-check=full --show-leak-kinds=all ./build-valgrind/main

For gcov coverage, configure a separate instrumented build and run the tests:

    cmake -S . -B build-gcov -DHVH_ENABLE_GCOV=ON -DCMAKE_BUILD_TYPE=Debug
    cmake --build build-gcov --target coverage -j$(nproc)

Generate a coverage report for an instrumented source file (after running tests):

    cd build-gcov
    gcov -o CMakeFiles/hvh_core.dir/Source/Models \
        CMakeFiles/hvh_core.dir/Source/Models/line.cpp.gcda

Use separate build directories; ASan, Valgrind, and gcov should not be enabled together.

### Test build command

    cmake -S . -B build
    cmake --build build --target run_tests -j$(nproc)
    ctest --test-dir build --output-on-failure


### Run the programm

    ./main

### Clean command

    cmake --build build --target clean

### WebSocket integration tests

From the project root with Node.js 22 or newer, install the client dependencies once
and run the suite.

    npm ci --prefix websocket/client
    cmake -S . -B build
    cmake --build build --target websocket_tests -j$(nproc)

Repeat the last command after changes. Each JSON file under `websocket/client/tests/`
runs against a fresh local server on a temporary port. No manual server startup is needed.
For each new file, add its relative path to `websocket/client/expected.json` with
one result per command in order. Numbers represent successful object IDs and
strings represent expected error codes. Missing or mismatched results fail the build.

### Client side run

The server accepts one client at a time. Disconnect the current client before connecting another. The drawing stays in memory until the server stops.

> Run the client in second terminal, it will automatically connect to server (if its already started)

    cd websocket/client

    npm install         (Optional, if not installed yet)

    node client.js


# Usage 

## Add Action

 *Query style`*

    Plane:  [Action, Type, [x, y, z], size, direction]
    Point:  [Action, Type, [x, y, z]]
    Line:   [Action, Type, [st_x, st_y, st_z], [end_x, end_y, end_z]]
    Circle: [Action, Type, [x, y, z], radius]


### *Explanation*

    1st parameter is the Action types`
        0 - Add
        1 - Update
        2 - Remove
        3 - Deactivate Plane
        4 - Activate Plane

    2nd parameter is the Object types`
        0 - Plane
        1 - Point
        2 - Line
        3 - Circle

    3rd parameter is Position (Vector3D), it is the same for all types`
        [x, y, z]

    4th parameter can differs depends on Object Type`
        For Plane: size (double value)
        For Point: nothing
        For Line:  2nd position (Vector3D)
        For Circle: radius (double value)

    5th parameter is only for Plane type`
        0 (Front)

        Direction types 
          0  Front  - { { 1, 0, 0 }, { 0, 1, 0 }, {  0, 0,  1 } }
          1  Back   - { {-1, 0, 0 }, { 0, 1, 0 }, {  0, 0, -1 } }
          2  Right  - { { 0, 0,-1 }, { 0, 1, 0 }, {  1, 0,  0 } }
          3  Left   - { { 0, 0, 1 }, { 0, 1, 0 }, { -1, 0,  0 } }
          4  Top    - { { 1, 0, 0 }, { 0, 0,-1 }, {  0, 1,  0 } }
          5  Bottom - { { 1, 0, 0 }, { 0, 0, 1 }, {  0,-1,  0 } }


Creating a plane requires **no active** plane. The new plane becomes *active* immediately.
Its position is the center of a square with side length *1 < size <= 10000*.
Circle radius and line lengths measured in the plane must be at least *EPSILON* (1e-9).

*To create another plane, deactivate the current one first with **Deactivate command** *.

**Add action Examples`**
``` JSON
        Add a plane:
            [0, 0, [0, 0, 0], 100, 0]

        Add a point:
            [0, 1, [1, 2, 0]]

        Add a line:
            [0, 2, [0, 0, 0], [3, 4, 0]]

        Add a circle:
            [0, 3, [1, 1, 0], 4]
```


## Update Action

Update a shape by its type and ID in the active plane. Planes cannot be updated.

*Query style*

    Point:  [1, type, id, [x, y, z]]
    Line:   [1, type, id, [start_x, start_y, start_z], [end_x, end_y, end_z]]
    Circle: [1, type, id, [x, y, z], radius]

### *Explanation*

The structure of the Update action is the same as for Add action, but it have additional parameter for providing ***ID*** right after *type* parameter.

**Update action examples`**
``` JSON
    Update a point:
            [1, 1, 2, [3, 4, 0]]

        Update a line:
            [1, 2, 3, [6, 8, 0], [15, 6, 0]]

        Update a circle:
            [1, 3, 4, [5, 5, 0], 10]
```

## Remove Action

Use action 2 with the object ID.
- Remove a shape only while its own plane is active.
- Remove a plane only when no plane is active. Send `[3]` first if any plane is active, even a different one.
- Removing a plane also removes all its shapes.


*Query style*

    [2, id]

Remove action examples`

    [2, 3]
    [2, 15]


## Deactivate Plane Action

*Deactivates the current active plane*
- *Only **Planes** can be deactivated*

 Deactivate action examples`

    [3]
   

## Activate Plane Action

*Choose the Id of the Plane you want to make an **Active***
- *You cant activate another plane without **Deactivating** the current plane* 

*Query style*

    [4, id]


### Using JSON file

*You can put the commands in a list inside a .json file:*

``` JSON    
[
    [0, 0, [0, 0, 0], 100, 0],   // Plane
    [0, 3, [1, 1, 0], 4]         // Circle
]
```

User response example`
``` JSON
//  Plane
{
    "status": "ok",
    "id": 1,
    "action": "add",
    "type": "plane",
    "position": [0, 0, 0],
    "size": 100,
    "direction": "front"
}

//  Circle
{
    "status": "ok",
    "id": 2,
    "action": "add",
    "type": "circle",
    "position": [1, 1, 0],
    "radius": 4
}
```

*Start the client using json file:*

        node client.js example.json

   *Or use a command* "file filename.json" *to give a json file while the program is working:*

        file example.json

*Note that only 1 client can connect at a time*

The commands in file run one by one, by order. There are test files that you can try in folders: plane, point, line, circle in following path` 

> websocket/client/tests/  



### WebSocket responses

The client prints one JSON object per message. Each successful command returns
`status`, `id` and `action`. Add and update also return `type`, `position` and
any shape parameters. Line positions are start points. The second endpoint is `end`.

```json
{"status":"ok","id":1,"action":"add","type":"plane","position":[0,0,0],"size":10,"direction":"front"}
{"status":"ok","id":2,"action":"add","type":"circle","position":[1,2,0],"radius":2}
{"status":"ok","id":2,"action":"update","type":"circle","position":[0,0,0],"radius":3}
{"status":"ok","id":2,"action":"remove"}
```

Command errors include `status` set to `error`, a machine-readable `code`, a
human-readable `reason` and the original `command` when available.



// TODO: Provide all JSON responses                    DONE
// RemoveAction made with array with all necessary checks and tests
// add coverage for integration (also add in readme)
// add unit testing build lines in readme              DONE
// Mak all integrations together
// Make responses for users like JSON                  DONE   
// Change the tests, make them longer, more like integrated tests
