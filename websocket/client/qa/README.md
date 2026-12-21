# QA command files

Build the project first. With port 8080 free, run all cases from the project root.

```sh
node --test websocket/client/qa/run.js
```

The runner starts a new server for each file. It sends the original file contents to preserve the digits in QA03 and QA07.

To try one JSON file manually, start a fresh server and run `node client.js qa/QA04.json` from `websocket/client`.

## Small object tests

Run a single case from the interactive client with `file qa/point/corner.json`. Start each file with a fresh server. [objectTests.js](objectTests.js) lists the expected replies in command order.

| Folder | Example |
| --- | --- |
| [plane](plane/) | `removePlaneTest.json` checks that deletion requires deactivation. |
| [point](point/) | `corner.json` places a point exactly at a corner. |
| [line](line/) | `minLength.json` accepts a line exactly EPSILON long. |
| [circle](circle/) | `tangent.json` accepts a circle tangent to the boundary. |

In the point, line and circle folders, a `neg` prefix means at least one command must fail with a specific error. The three shape folders share names for common scenarios. For example, `negEditOtherPlane.json` checks ownership when two planes have identical geometry. `negDepth.json` rejects tiny depth offsets during creation and update.

Run only the line cases from the project root with `node --test --test-name-pattern='^line/' websocket/client/qa/run.js`.

## Regression and lifecycle cases

| File | Expected behavior |
| --- | --- |
| QA01.json | Creates a plane and point 2. The runner sends the decoded QA01.raw input as a separate text message. Expect InvalidCommand, then a successful update of point 2. |
| QA02.json | Removing point 2 from a different active plane fails. After deactivation, removing plane 3 leaves point 2 available on plane 1. |
| QA03.json | Both forms of 1e-400 fail. 1e-300 and exact zero succeed. |
| QA04.json | Accept positions beyond X = 10000 inside the translated plane. Reject points, endpoints and circles extending past the edges. |
| QA06.json | Invalid radii produce InvalidGeometry before the center is checked. A valid radius with an invalid center produces OutOfBounds. |
| QA07.json | Reject the first three sizes above 10000, including the quoted and scientific forms. Accept 10000 and values just below. |
| QA08.json | Reject zero activation ID. Valid activation still succeeds. |
| QA09.json | Reject missing circle radius and malformed line endpoint. Accept the final circle. |
| planeFlow.json | Add, update and remove all three shapes before creation, after deactivation, across Front and Right planes and after deleting planes. |
| identicalPlanes.json | Check that matching coordinates never give access to another plane's shapes. |
| invalidShapes.json | Reject extra plane IDs, incomplete updates, incorrect types and invalid geometry. Confirm that later commands succeed. |

QA01.raw stores the NUL byte as printable `\0`. Use the runner to convert it to a NUL byte before sending the message.

QA02 covers the closest sequence available to the client. The original C++ reproduction also called `part.GetPlane(3).AddShape(2)` before deleting plane 3. No JSON command exposes that operation.

QA08 also has a direct C++ test in `tests/negative_flow_test.cpp`. QA09 exercises malformed client inputs through the parser.
