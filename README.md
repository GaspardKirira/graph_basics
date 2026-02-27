# graph_basics

Minimal graph primitives with BFS and DFS traversal utilities.

`graph_basics` provides deterministic adjacency-list graph helpers with
breadth-first search and depth-first search traversal utilities.

Header-only. Zero external dependencies.

## Download

https://vixcpp.com/registry/pkg/gaspardkirira/graph_basics

## Why graph_basics?

Graph problems appear everywhere:

-   Connected components
-   Shortest paths in unweighted graphs
-   Traversal order inspection
-   Reachability analysis
-   Interview and competitive programming problems

Rewriting BFS and DFS repeatedly often leads to:

-   Missing visited checks
-   Incorrect queue or stack logic
-   Boundary bugs
-   Inconsistent traversal semantics

This library provides:

-   Explicit adjacency-list graph type
-   Directed and undirected edge helpers
-   Deterministic BFS traversal
-   Deterministic DFS traversal
-   BFS shortest-path distances
-   Bounds checking for node safety

No dynamic graph classes\
No hidden recursion\
No templates complexity\
No heavy abstractions

Just minimal traversal primitives.

## Installation

### Using Vix Registry

``` bash
vix add gaspardkirira/graph_basics
vix deps
```

### Manual

``` bash
git clone https://github.com/GaspardKirira/graph_basics.git
```

Add the `include/` directory to your project.

## Dependency

Requires C++17 or newer.

No external dependencies.

## Quick Examples

### BFS Traversal

``` cpp
#include <graph_basics/graph_basics.hpp>
#include <iostream>

int main()
{
  using namespace graph_basics;

  AdjList g = build_undirected(
      4,
      {
          {0, 1},
          {0, 2},
          {1, 3},
          {2, 3},
      });

  auto order = bfs_order(g, 0);

  for (int v : order)
    std::cout << v << " ";
}
```

### DFS Traversal

``` cpp
#include <graph_basics/graph_basics.hpp>
#include <iostream>

int main()
{
  using namespace graph_basics;

  AdjList g = build_directed(
      4,
      {
          {0, 1},
          {0, 2},
          {1, 3},
          {2, 3},
      });

  auto order = dfs_order(g, 0);

  for (int v : order)
    std::cout << v << " ";
}
```

### Shortest Path Distances (Unweighted Graph)

``` cpp
#include <graph_basics/graph_basics.hpp>
#include <iostream>

int main()
{
  using namespace graph_basics;

  AdjList g = build_undirected(
      5,
      {
          {0, 1},
          {1, 2},
          {2, 3},
          {3, 4},
      });

  auto dist = bfs_distances(g, 0);

  for (std::size_t i = 0; i < dist.size(); ++i)
    std::cout << "node " << i << " -> " << dist[i] << "\n";
}
```

## API Overview

``` cpp
using AdjList = std::vector<std::vector<int>>;

AdjList make_graph(std::size_t n);

void add_directed_edge(AdjList& g, int u, int v);
void add_undirected_edge(AdjList& g, int u, int v);

AdjList build_directed(
  std::size_t n,
  const std::vector<std::pair<int,int>>& edges);

AdjList build_undirected(
  std::size_t n,
  const std::vector<std::pair<int,int>>& edges);

std::vector<int> bfs_order(const AdjList& g, int start);
std::vector<int> bfs_distances(const AdjList& g, int start);
std::vector<int> dfs_order(const AdjList& g, int start);
```

## Complexity

Let:

-   `V` = number of vertices
-   `E` = number of edges

BFS:

-   Time: O(V + E)
-   Space: O(V)

DFS:

-   Time: O(V + E)
-   Space: O(V)

Shortest path via BFS (unweighted):

-   Time: O(V + E)

## Semantics

-   Nodes are indexed in range `[0, n)`
-   Traversal order depends on adjacency insertion order
-   All bounds are checked and throw `std::out_of_range` if invalid
-   DFS implementation is iterative and deterministic

## Design Principles

-   Explicit adjacency-list representation
-   Deterministic traversal
-   No recursion by default
-   No allocation beyond required containers
-   Header-only simplicity
-   Suitable for interviews, education, and competitive programming

This library provides primitives only.

If you need:

-   Weighted shortest paths
-   Dijkstra
-   Bellman-Ford
-   Topological sorting
-   Strongly connected components

Build them on top of this layer.

## Tests

Run:

``` bash
vix build
vix tests
```

Tests verify:

-   BFS traversal order
-   DFS traversal order
-   Shortest-path distances
-   Bounds checking behavior

## License

MIT License\
Copyright (c) Gaspard Kirira

