# Australian Domestic Flight Information System

A menu-driven C++ console application that loads Australian domestic flight data from a CSV file. It lets you search routes and compute statistics. It also runs graph algorithms (Dijkstra and Prim) on the flight network.


## Features

| # | Option | Input |
|---|--------|-------|
| 1 | Search flights between two cities | 2 cities, year |
| 2 | Total passenger trips for a year | year |
| 3 | Busiest airport (most aircraft trips) | year |
| 4 | Average passenger load factor | year |
| 5 | Direct flights from a city | year, month, city |
| 6 | Top 3 most common routes for each month | year |
| 7 | Total distance flown by aircraft | year, month |
| 8 | Route with the highest seat availability | year, month |
| 9 | Months with highest and lowest activity | year |
| 10 | List all cities (airports) | year, month |
| 11 | Shortest distance from a city to all others (Dijkstra) | year, month, source city |
| 12 | Minimum Spanning Tree of routes (Prim) | year, month |
| 0 | Exit | none |

Valid years are **1984 to 2020**, and valid months are **1 to 12**.

## Data Structures and Algorithms
- **Doubly linked list:** stores one node per flight record (cities, passenger trips, aircraft trips, load factor, distance, seats, year, month).
- **Graph (adjacency list):** `unordered_map<string, list<pair<string,int>>>`, with distance in km as the edge weight. The graph is built for a chosen year and month.
- **Dijkstra's algorithm:** uses a `set<pair<int,string>>` as a priority queue.
- **Prim's algorithm:** builds the MST and prints the total weight in km.
- **Other tools:** `unordered_map` and `unordered_set` for counting and unique cities, and `sort` with a lambda for ranking routes.

## Project Structure

```
.
├── project.cpp        # Full source code
├── flightdata.csv     # Dataset (must be in the same folder as the executable)
├── Project-Report.pdf # Project report
└── README.md
```

## Dataset
`flightdata.csv` is read at startup, and the first line (header) is skipped. These columns are used:

| Column index | Field |
|--------------|-------|
| 0 | City 1 |
| 1 | City 2 |
| 3 | Passenger trips |
| 4 | Aircraft trips |
| 5 | Passenger load factor |
| 6 | Distance (km) |
| 9 | Seats |
| 10 | Year |
| 11 | Month |

## Requirements
- A C++ compiler with C++11 support or newer (g++, clang++ or MSVC)

## Build and Run

```bash
g++ -std=c++11 project.cpp -o flights
./flights          # Linux / macOS
flights.exe        # Windows
```

Run it from the folder that contains `flightdata.csv`.

## Example Session

```
Welcome to the Australian Domestic Flight Information System!

1.Search for Flights Between Cities
2.Calculate Total Passenger Trips for a Year
...
12.Find the shortest connection between all routes (MST)

Select one of the above options(0 to exit): 2
Enter the year(1984-2020):
2019

Total passenger trips for the year 2019 are: ...
```

## Notes and Tips
- City names are not case-sensitive in the search option (option 1).
- Option 1 reads each city with `cin >>`, so type city names as a single word, or use the format used in the CSV.
- For Dijkstra (option 11), type the source city in capital letters, exactly as shown in the printed list.
- The graph is undirected, so a route works in both directions.

## Known Limitations
- Several functions don't check that the input is a number, so entering text can crash the program.
- Option 4 divides by the number of records, so a year with no records gives an invalid result.
- The Dijkstra and Prim results are for one month at a time, not for the whole year.
- If the graph has disconnected parts, Prim's output may cover only part of the network.

## Future Improvements
- Better input validation.
- Support for city names with spaces.
- A GUI or web front end.
- Charts of monthly passenger trends.
