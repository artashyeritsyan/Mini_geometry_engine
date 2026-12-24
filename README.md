 # HVH mini engine

#   Setup

### Building the project

Run these commands from the repository root, where `CMakeLists.txt` lives.

    cmake -S . -B build
    cmake --build build --parallel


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

From the project root, use Node.js 22 or newer. Install the locked dependencies
once with `npm ci`, then run `npm test` after changes.

    npm ci --prefix websocket/client
    npm test --prefix websocket/client

The npm test script configures CMake and runs the same suite as these commands.

    cmake -S . -B build
    cmake --build build --target websocket_tests -j$(nproc)

Each JSON file under `websocket/client/tests/` runs against a fresh local C++ server on a temporary port. The Node.js runner sends the commands and checks one response per command in order. Add each file's relative path to `websocket/client/expected.json`. Numbers represent successful IDs, arrays represent ordered batch removal IDs and strings represent expected error codes.

Look for `PASS` or `FAIL` next to each file and a final count of passed scenarios. 

### WebSocket integration coverage

Use GCC and gcov to measure the C++ code executed by the WebSocket scenarios.

    cmake -S . -B build-gcov -DHVH_ENABLE_GCOV=ON -DCMAKE_BUILD_TYPE=Debug
    cmake --build build-gcov --target websocket_coverage -j$(nproc)
    cat build-gcov/websocket-coverage.txt

The report includes models, Part, actions, parser, controller and networking.
It excludes JavaScript and the test server entry point. The separate unit test target `coverage` writes `build-gcov/coverage.txt` with narrower filters. 
Run the two targets sequentially because each resets the shared gcov counters.
Both text reports remain available after the runs.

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
        5 - Extrude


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


- Creating a plane requires **no active** plane. The new plane becomes *active* immediately. 
- Its position is the center of a square with side length *1 < size <= 10000*.

*To create another plane, deactivate the current one first with **Deactivate command** *.

**Add action Examples`**
``` JSON
    Add a plane:
        [0, 0, [0, 0, 0], 100, 0]
    Response:     
    {"status": "ok", "id": 1, "action": "add", "type": "plane", "position": [0, 0, 0], "size": 100, "direction": "front"}
    
    
    Add a point:
        [0, 1, [1, 2, 0]]
    Response:     
    {"status": "ok", "id": 2, "action": "add", "type": "point", "position": [1, 2, 0]}      


    Add a line:
        [0, 2, [0, 0, 0], [3, 4, 0]]
    Response:     
    {"status": "ok", "id": 3, "action": "add", "type": "line", "position": [0, 0, 0], "end": [3, 4, 0]}      

    
    Add a circle:
        [0, 3, [1, 1, 0], 4]
    Response:
    {"status": "ok", "id": 4, "action": "add", "type": "circle", "position": [1, 1, 0], "radius": 4}    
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
    Response:
    {"status":"ok","id":2,"action":"update","type":"point","position":[3,4,0]}
    
    
    Update a line:
        [1, 2, 3, [6, 8, 0], [15, 6, 0]]
    Response:
    {"status":"ok","id":3,"action":"update","type":"line","position":[6,8,0],"end":[15,6,0]}


    Update a circle:
        [1, 3, 4, [5, 5, 0], 10]
    Response:
    {"status":"ok","id":4,"action":"update","type":"circle","position":[5,5,0],"radius":10}
```

## Remove Action

Send `[2, id]` to remove one object or `[2, [id1, id2, ...]]` to remove a multiple objects.
The command returns one response. In case if there are only one ID in command (without array)  `[2, 5]` or one ID in array   `[2, [5]]` for array of objects .

Remove action examples`
```json
Remove 1 Object:
    [2, 5]

Response:
    {"status":"ok","action":"remove","id":5}
```

For `[2, [4, 2, 3]]`, the response lists only the requested IDs in input order.

```json
Remove multiple Objects:    
    [2, [4, 2, 3]]  

Response:
    {"status":"ok","action":"remove","ids":[4,2,3]}
```

- Removing a plane also deletes all its shapes. 
- To *Remove* an any *Plane* you need to be in *Deactivated* mode. So you cant remove a plane if there are *active* plane
- If any check fails, all objects, plane memberships and the active
plane stay unchanged.
    *   *For example, if points 2 and 3 exist on the active plane and ID 999 is missing, `[2, [2, 3, 999]]` fails and a subsequent
`[2, [2, 3]]` can still remove both points.*

If ID 1 is a **plane** and IDs 2 and 3 are **shapes**, the server returns this error.

```json
{
  "status": "error",
  "code": "WrongObjectType",
  "reason": "Cannot remove planes and shapes together",
  "command": [2, [1, 2, 3]]
}
```



## Deactivate plane Action

*Deactivates the current active plane*
- *Only **Planes** can be deactivated*

 Deactivate action examples`
```json    
Deactivate:   
    [3]
    
Response:
    {"status":"ok","id":1,"action":"deactivate"}
```


## Activatate plane Action

*Choose the Id of the Plane you want to make an **Active***
- *You cant activate another plane without **Deactivating** the current plane* 

*Query style*

```json      
Activate:
    [4, 1]

Response:
    {"status":"ok","id":1,"action":"activate"}
```


# Exctrude Action

***Exctrude** works only for Circle or Lines array that creates a closed contur poligon*

Query style`

    Extrude a Circle:  [5, id, direction, height]
    Extrude a Polygon: [5, [id1, id2, id3, ...], direction, height]

Direction **`0`** is for extruding in *positive* normal vector of the active plane
Direction **`1`** for extruding to *opposite* of the normal vector

*Note that `height` can be only positive value, and bigger than `1e-9`*

Exctrude action examples`
```json
Extrude a Circle:
    [5, 2, 0, 10]

Response:
    {"status":"ok","action":"extrude","id":5,"direction":0, "height":10}               // TODO: add a Topology print
    
    
Extrude a Polygon:
    [5, [1, 2, 3, 4], 1, 10]

Response:
    {"status":"ok","action":"extrude","ids":[1, 2, 3, 4], "direction":1, "height":5}  // TODO: add a Topology for extruded object
```

There are two types of *Faces*:  `Planar` and `Cylindric`. Two types of *Edges*: `Line` and `Circle`

**To extrude a polygon all the provided *Ids* must be only *Lines* and be a part of the same *Plane*, in other case the command wont work**
**For Circle extrude you must provide a single *Id* of *Circle* object, that inside of the current *Active* plane.**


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

        node client.js

   *Or use a command* "file filename.json" *to give a json file while the program is working:*

        file example.json

*Note that only 1 client can connect at a time*

The commands in file run one by one, by order. There are test files that you can try in folders: plane, point, line, circle in following path` 

> websocket/client/tests/ 
