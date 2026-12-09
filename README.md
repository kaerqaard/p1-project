# Epidemic Spread Simulation

A C11 project that simulates the spread of an infectious disease through a randomly generated social network. Individuals are represented as nodes, connections represent social contacts, and the simulation tracks the population using an extended SIR model.

The model tracks four outcomes:

- **Susceptible (S):** not currently infected and can become infected.
- **Infected (I):** currently infected and potentially able to transmit the disease.
- **Recovered (R):** recovered from the infection.
- **Dead (D):** died during the simulation.

The simulation also assigns each individual to an age group and lets the user apply vaccination and social-isolation measures before the simulation starts.

## Features

- Generates a random population and an undirected social network.
- Assigns individuals to young, adult, and elderly age groups.
- Starts with a user-selected number of infected individuals.
- Simulates infection, recovery, and age-dependent mortality.
- Supports vaccination of a selected age group.
- Supports social isolation by removing a proportion of connections for a selected age group.
- Prints the number of susceptible, infected, recovered, and deceased individuals for each period.
- Tracks the peak number of simultaneous infections.
- Includes a Raylib-based SIR graph implementation (`src/sir_graph.c`); its call from `main.c` is currently commented out.

## Requirements

- A C compiler with C11 support (for example, GCC or Clang).
- [CMake](https://cmake.org/) 3.20 or newer.
- An internet connection when configuring the project for the first time, because CMake downloads [Raylib 5.5](https://github.com/raysan5/raylib) through `FetchContent`.

## Build

From the project root, run:

```sh
cmake -S . -B build
cmake --build build
```

The executable is named `p1_project`.

Typical executable locations:

- Linux/macOS: `./build/p1_project`
- Windows: `build\\Debug\\p1_project.exe` or `build\\Release\\p1_project.exe`, depending on the generator and configuration.

If your CMake generator places the executable elsewhere, use the path reported by your build tool.

## Run

On Linux or macOS:

```sh
./build/p1_project
```

On Windows, run the generated `p1_project.exe` from the appropriate build directory.

The program asks for the following inputs:

1. **Number of periods** to simulate.
2. **Number of nodes** in the population.
3. **Number of initially infected nodes.**
4. **The disease's R₀ value.**
5. **Number of age groups to isolate** (enter `0` for none), followed by the group code for each selection.
6. **Number of age groups to vaccinate** (enter `0` for none), followed by the group code for each selection.

The age-group codes are:

| Code | Group |
|---|---|
| `y` | Young |
| `a` | Adult |
| `e` | Elderly |

The simulation prints the initial population and then the S, I, R, and D counts for each period. It stops early if there are no infected individuals left.

**Input note:** Use sensible positive values for the population and period count, and make sure the initial infected count does not exceed the population. The current program uses `scanf` and does not provide comprehensive validation for invalid input.

## Model overview

### Population and network

Each node represents one individual. The program assigns each node an age group and creates a symmetric connection matrix, so a connection between two individuals is represented in both directions.

The age-group connection targets defined in `include/network.h` are:

| Age group | Connection target |
|---|---:|
| Young | 15.0 |
| Adult | 12.0 |
| Elderly | 5.5 |

These targets are used to calculate the probabilities of connections within and between age groups. The network is generated randomly, so results can vary between runs.

### Disease progression

The simulation uses the following parameters, defined in `include/simulation.h`:

| Parameter | Value | Purpose |
|---|---:|---|
| `infectious_period` | 9 | Used when calculating the per-contact infection probability. |
| `recovery_period` | 0.14 | Used as the base recovery rate. |
| `days_before_infectious` | 5 | Delay before an infected node is considered infectious to its contacts. |
| `time_until_node_can_recover` | 10 | Minimum infection duration before recovery can occur. |

The user supplies R₀. The program derives its infection and recovery rates from R₀ and the constants above. Vaccinated nodes use one tenth of the calculated infection probability used for unvaccinated nodes.

Mortality probabilities are implemented separately for the three age groups in `src/simulation.c`.

### Randomness and reproducibility

The random number generator is seeded from the current time when the program starts. Consequently, running the same inputs again will generally produce a different network and different simulation results.

## Project structure

```text
.
├── CMakeLists.txt
├── include/
│   ├── interface.h
│   ├── network.h
│   ├── parameters.h
│   ├── simulation.h
│   ├── sir_graph.h
│   └── sir_test.h
├── src/
│   ├── interface.c
│   ├── main.c
│   ├── network.c
│   ├── parameters.c
│   ├── simulation.c
│   └── sir_graph.c
└── test/
    └── sir_test.c
```

| File | Responsibility |
|---|---|
| `src/main.c` | Entry point; collects inputs, creates the network, applies interventions, and runs the simulation loop. |
| `src/network.c` | Creates the population and social connections, and counts infectious neighbours. |
| `src/parameters.c` | Applies social isolation and vaccination. |
| `src/simulation.c` | Calculates disease progression and counts SIR/death totals. |
| `src/interface.c` | Handles terminal input and output. |
| `src/sir_graph.c` | Contains the Raylib graph-rendering implementation. |
| `test/sir_test.c` | Contains a separate, interactive basic SIR calculation. |
| `include/` | Header files, data structures, and model constants. |
| `CMakeLists.txt` | Configures the executable and the Raylib dependency. |

## Tests and graph

The `test/sir_test.c` file contains a separate basic SIR calculation that reads values from standard input. It is compiled into the executable, but it is not called by the main simulation and is not configured as an automated test suite.

Likewise, the Raylib graph function is present in the project, but the call to it in `src/main.c` is commented out. The normal program therefore reports results in the terminal rather than opening the graph window.

## Configuration

The main model constants are defined in:

- `include/network.h` — age-group connection targets and network-related types.
- `include/simulation.h` — infectious period, recovery rate, infectious delay, and recovery delay.

Change these values and rebuild the project to experiment with different model assumptions.

## Limitations

- The simulation is stochastic; individual runs are not directly reproducible with the current time-based random seed.
- User input is read with `scanf` and is not comprehensively validated.
- The graphing function and the separate basic SIR routine are included in the source but are not part of the default main execution flow.
- This is an educational simulation, not a validated epidemiological forecasting tool. Its outcomes depend on the assumptions and parameter values implemented in the code.

## License

No license is currently specified in the project. Add a `LICENSE` file before distributing the project if you want to grant others explicit reuse rights.
