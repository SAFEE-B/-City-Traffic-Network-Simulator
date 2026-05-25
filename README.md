# City Traffic Network Simulator

A C++ simulation of a city traffic management system, built as a semester 3 probability/DSA project. Models a directed road network with traffic signals, vehicle routing, emergency vehicles, and real-time congestion tracking — rendered visually using SFML.

## Features

- **Graph-based road network** — directed weighted graph loaded from CSV; intersections are nodes (A–Z), roads are weighted edges (travel time in seconds)
- **Dijkstra's algorithm** — computes shortest paths for regular vehicles
- **A* search** — used for emergency vehicles with a priority-adjusted heuristic
- **Traffic signal management** — each intersection has a configurable green time; signals rotate across incoming roads using a min-heap priority queue
- **Vehicle priority system** — High (1), Medium (2), Normal (3); emergency vehicles queue ahead at signals
- **Dynamic road blocking** — roads can be blocked at runtime; affected vehicles automatically reroute
- **Traffic monitor** — tracks live vehicle counts per road segment
- **SFML visualization** — renders intersections, roads, and vehicles with smooth interpolated movement

## Data Files (required at runtime)

| File | Description |
|------|-------------|
| `road_network.csv` | Edges: `Intersection1,Intersection2,TravelTime` |
| `traffic_signals.csv` | Signal green times: `Intersection,GreenTime` |
| `road_closures.csv` | Road status: `Intersection1,Intersection2,Status` |
| `vehicles.csv` | Regular vehicles: `VehicleID,Start,End` |
| `emergency_vehicles.csv` | Emergency vehicles: `VehicleID,Start,End,Priority` |
| `arial.ttf` | Font used by the SFML renderer |

All files must be placed in the working directory when running the executable.

## Menu Options

```
0. Exit
1. Display City Traffic Network (SFML window)
2. Display Traffic Signal Status
3. Display Blocked Road Status
4. Display Vehicle Routes
5. Track Vehicle Movements (advance simulation by one tick)
6. Display Vehicle Counts on Roads
7. Block a Road
```

## Building

Requires Visual Studio with SFML linked (included under `Dependencies/SFML`).

1. Open `Project.sln` in Visual Studio
2. Set configuration to **Debug x64** (or Release)
3. Build (`Ctrl+Shift+B`)

## Dependencies

- [SFML](https://www.sfml-dev.org/) — graphics, window, and system modules

## Project Structure

```
main.cpp                  — all simulation logic (Graph, Vehicle, SignalManager, etc.)
Project.sln / .vcxproj   — Visual Studio solution files
Dependencies/SFML/        — SFML headers and libraries
```
