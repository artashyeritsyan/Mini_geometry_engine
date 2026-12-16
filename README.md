 # HVH mini engine

#   Setup

### Building the project

    cmake -B build
    cmake --build build -j$(nproc)


### Test build command

    ctest --test-dir build


### Run the programm

    ./main


### Client side run

> Run the client in second terminal, it will automatically connect to server (if its already started)

    cd websocket/client

    npm install         (Optional, if not installed yet)

    node client.js


# Usage 

### Add Acton example
 
    {"action": 0, "type": 0, "position": [0, 0, 0], "size": 100, "direction": 0}


### *Explanation*

    1st parameter is the Action types`
        0 - Add
        1 - Update
        2 - Remove
        3 - Change Plane

    2nd parameter is the Object types`
        0 - Plane
        1 - Point
        2 - Line
        3 - Circle

    3rd parameter is Position (Vector3D), it is the same for all types`
        "position": [x, y, z]  

    4th parameter can differs depends on Object Type`
        For Plane: size (double value)
        For Point: nothing
        For Line:  2nd position (Vector3D)
        For Circle: diameter (double value)

    5th parameter is only for Plane type`
        "direction": 0

        Direction types 
          0  Front  - { { 1, 0, 0 }, { 0, 1, 0 }, {  0, 0,  1 } }
          1  Back   - { {-1, 0, 0 }, { 0, 1, 0 }, {  0, 0, -1 } }
          2  Right  - { { 0, 0,-1 }, { 0, 1, 0 }, {  1, 0,  0 } }
          3  Left   - { { 0, 0, 1 }, { 0, 1, 0 }, { -1, 0,  0 } }
          4  Top    - { { 1, 0, 0 }, { 0, 0,-1 }, {  0, 1,  0 } }
          5  Bottom - { { 1, 0, 0 }, { 0, 0, 1 }, {  0,-1,  0 } }


    Actions Examples`

        Add a plane:
            {"action": 0, "type": 0, "position": [0, 0, 0], "size": 100, "direction": 0}

        Add a point:
            {"action": 0, "type": 1, "position": [1, 2, 0]}

        Add a line:
            {"action": 0, "type": 2, "position": [0, 0, 0], "end": [3, 4, 0]}

        Add a circle:
            {"action": 0, "type": 3, "position": [1, 1, 0], "diameter": 4}

### Update Action

*Not implemented yet.*


### Remove Action

*You can choose an id of the shapes only in the **Active** Plane*

    {"action": 2, "id": 3}


### Change Plane Action   *(not implemented yet)*

*Choose the Id of the Plane you want to make an **Active***

    {"action": 3, "id": 1}



### Using JSON file

*You can put the commands in a list inside a .json file:*

    [
      {"action": 0, "type": 0, "position": [0, 0, 0], "size": 100, "direction": 0},
      {"action": 0, "type": 3, "position": [1, 1, 0], "diameter": 4}
    ]


*Start the client using json file:*

        node client.js example.json

   *Or use a command* "file filename.json" *to give a json file while the program is working:*

        file example.json

The commands in file run one by one, by order. There is an example files that you can try in following paths`

> websocket/client/testAdd.json
websocket/client/testRemove.json 
websocket/client/test1.json




