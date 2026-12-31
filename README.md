# FleetSim
A C++ simulator where a fleet of warehouse robots plans routes through a shared warehouse so they never collide.

## Build and run 
```
clang++ -std=c++17 -Wall -Wextra src/main.cpp -o fleetsim && ./fleetsim
```
The program loads maps/warehouse.map, sends random orders to 3 robots for 500 ticks, and prints orders completed, orders still waiting, average wait and collisions.
Tests are in tests/. Each one builds and runs the same way, for example:
```
clang++ -std=c++17 -Wall -Wextra tests/test_collisions.cpp -o test_collisions && ./test_collisions
```

## How it works
The warehouse used here is a 9 x 13 grid map, where the robots pick up and drop off orders. Orders arrive randomly, and a Fleet gives each one to a robot that is available. 
A robot finds a route using BFS and uses A* to improve upon the BFS by using a heuristic function to guess the remaining distance from its current position to the goal, so the robot searches less. 
If each robot plans alone, there will be collisions. To fix this problem, we use an algorithm called Cooperative A* (space-time A*). Unlike regular A*, where it only plans with a location in mind, time (referred to as ticks) is accounted for as well. Essentially, the robots will reserve the squares and moves they will use at each tick, so later robots plan around them. 
The data structures files I implemented to study for my data structures and algorithms final are used throughout this project.

<img width="400" height="412" alt="ScreenRecording2026-12-31at00 23 52online-video-cutter com-ezgif com-video-to-gif-converter" src="https://github.com/user-attachments/assets/5bd0408c-e077-496c-a465-028a5989d409" />


## Results
Same setup for both runs: 13x9 warehouse map, 3 robots, 500 ticks, random orders (seed 0).

| Planner | Collisions | Orders completed | Orders still waiting | Average wait (ticks) |
|---|---|---|---|---|
| Plain A* (each robot plans alone) | 48 | 97 | 3 | 8.66 |
| Space-time A* (robots reserve squares per tick) | 0 | 93 | 7 | 13.19 |

Space-time A* removed every collision. The cost is that robots wait more for routes to clear, so fewer orders were completed. These numbers come from a single run (seed 0) rather than an average over many.

## Known limits
- A robot that has finished an order stays parked on its drop-off. If a later order needs that location, the order waits until the robot moves.
- Orders are handed out first come, first served. If the order at the front of the queue cannot be planned, the orders behind it wait too.

## About this project
FleetSim began as a way to implement core data structures from scratch to study for my data structures and algorithms final. It grew into a full multi-robot pathfinding simulator, and along the way I taught myself ROS 2, A*, and multiple variations of BFS using various resources and LLMs such as Claude.

### Technical Highlights: 
- From-Scratch Algorithms & Data Structures: Custom implementations of BFS, A*, and underlying priority queues/grids written without external pathfinding libraries.
- Multi-Agent Coordination: Inspired by David Silver's "Cooperative Pathfinding" (AIIDE, 2005) to handle multi-agent path planning and collision avoidance.
- ROS 2 & Simulation: Built a modular simulation environment integrating ROS 2 nodes and services for path requests and state updates.
- Zero-Dependency Visualization: Real-time terminal rendering built directly with ANSI escape codes.

References
• Silver, D. (2005). Cooperative Pathfinding. [https://cdn.aaai.org/AIIDE/2005/AIIDE05-020.pdf](https://cdn.aaai.org/AIIDE/2005/AIIDE05-020.pdf)

Licence
MIT. 


