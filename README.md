 HVH mini engine

#   Setup

### Building the project

    cmake -B build
    cmake --build build -j$(nproc)


### Test build command

    ctest --test-dir build


### Run the programm

    ./main

### Client side run

Run the client in second terminal, it will automatically connect to server (if its already started)

    cd websocket/client

    npm install         // Optional, if not installed yet

    node client.js


# Usage 

### Add Acton example
 
 {"action": 0, "type": 0, "position": [0, 0, 0], "size": 100, "direction": 0}

    {"action": 0, "type": 0, "position": [0, 0, 0], "size": 100, "direction": 0}


    1st parameter is the Action types`
        0 - Add
        1 - Update
        2 - Remove

    2nd parameter is the Object types`
        0 - Plane
        1 - Point
        2 - Line
        3 - Circle

    3rd parameter is Position (Vector3D), it is the same for all types`
        "position": [0, 0, 0]  

    4th parameter can differs depends on Object Type`
        For Plane: size (double value)
        For Point: nothing
        For Line:  2nd position (Vector3D)
        For Circle: diameter (double value)

    5th parameter is only for Plane type`
        "direction": 0

        Direction types 
            Front  - { { 1, 0, 0 }, { 0, 1, 0 }, {  0, 0,  1 } }
            Back   - { {-1, 0, 0 }, { 0, 1, 0 }, {  0, 0, -1 } }
            Right  - { { 0, 0,-1 }, { 0, 1, 0 }, {  1, 0,  0 } }
            Left   - { { 0, 0, 1 }, { 0, 1, 0 }, { -1, 0,  0 } }
            Top    - { { 1, 0, 0 }, { 0, 0,-1 }, {  0, 1,  0 } }
            Bottom - { { 1, 0, 0 }, { 0, 0, 1 }, {  0,-1,  0 } }


    Actions Examples`

        Add a plane:
            {"action": 0, "type": 0, "position": [0, 0, 0], "size": 100, "direction": 0}

        Add a point:
            {"action": 0, "type": 1, "position": [1, 2, 0]}

        Add a line:
            {"action": 0, "type": 2, "position": [0, 0, 0], "end": [3, 4, 0]}

        Add a circle:
            {"action": 0, "type": 3, "position": [1, 1, 0], "diameter": 4}

### Remove Action

You can choose an id of the shapes only in the Active Planes

    {"action": 2, "id": 3}

### Update

Not implemented yet.



You can put the commands in a list inside a .json file:

    [
      {"action": 0, "type": 0, "position": [0, 0, 0], "size": 100, "direction": 0},
      {"action": 0, "type": 3, "position": [1, 1, 0], "diameter": 4}
    ]

    And  start the client with it:

        node client.js example.json

    or, when the client is already running, type:

        file example.json

They run one by one, in order. There's a ready example in
websocket/client/example.json you can try.
