# Campus Network and Bandwidth System

A C-based console application designed to manage and analyze a campus network. This project uses graph algorithms to optimize network cabling costs, find shortest paths, and calculate maximum bandwidth between campus buildings.

## Project Overview

The Campus Network and Bandwidth System helps manage connections between different campus buildings. It analyzes installation costs, network latency, and bandwidth capacity using different Data Structures and Algorithms.

## Features

- **Enter Network Data:** Add building names and network connection details.
- **Display Network:** View all buildings and their network connections.
- **Minimum Cost Cabling:** Find the minimum cost required to connect all buildings using Kruskal's Algorithm.
- **Shortest Path:** Find the lowest-latency path between buildings using Dijkstra's Algorithm.
- **Maximum Bandwidth:** Calculate the maximum network flow between two buildings using the Ford-Fulkerson Algorithm.
- **Sort Network Links:** Sort network connections by bandwidth using Quick Sort.
- **Interactive Console Menu:** Easy-to-use menu-driven interface.

## Algorithms Used

| Algorithm | Purpose |
|---|---|
| Kruskal's Algorithm | Minimum Cost Spanning Tree |
| Dijkstra's Algorithm | Shortest Path |
| Ford-Fulkerson Algorithm | Maximum Bandwidth / Flow |
| BFS (Breadth-First Search) | Finding Augmenting Paths |
| Quick Sort | Sorting Network Links |

## Technologies Used

- Programming Language: C
- IDE: Code::Blocks
- Data Structure: Graph, Adjacency Matrix, Array
- Platform: Windows

## Requirements

- Windows 10/11
- Code::Blocks IDE
- GCC Compiler

## How to Run

### Method 1: Using Code::Blocks

1. Download or clone this repository.
2. Open Code::Blocks.
3. Open the `CampusNetwork.cbp` project file.
4. Click the Build and Run button.
5. The console application will start.
6. Follow the menu instructions.

### Method 2: Using GCC Compiler

Open the terminal in the project folder.

Compile the program:

```bash
gcc main.c -o CampusNetwork
```

Run on Windows:

```bash
CampusNetwork.exe
```

## How to Use

1. Select option `1` to enter network data.
2. Enter the number of campus buildings.
3. Enter the building names.
4. Enter the number of network links.
5. Provide the following details for each link:
   - Source Building
   - Destination Building
   - Installation Cost
   - Latency
   - Bandwidth
6. Select option `2` to display network information.
7. Select option `3` to calculate minimum cabling cost.
8. Select option `4` to find the shortest path.
9. Select option `5` to calculate maximum bandwidth.
10. Select option `6` to sort network links.
11. Select option `0` to exit the application.

## Project Structure

```text
Campus-Network-and-Bandwidth-System/
│
├── CampusNetwork.cbp
├── CampusNetwork.depend
├── main.c
├── README.md
│
└── screenshots/
    └── campus-network-menu.png
```

## Project Limitations

- Supports a maximum of 50 buildings.
- Supports a maximum of 200 network links.
- Building names should be entered as single words.
- Network data is stored during program execution and is not saved permanently.

## Future Improvements

- Add file handling for permanent data storage.
- Develop a graphical user interface.
- Add network performance monitoring.
- Implement database integration.

## Author

**Ashim Debnath**

## License

This project is developed for educational and academic purposes.
