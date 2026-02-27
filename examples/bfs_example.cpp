#include <graph_basics/graph_basics.hpp>
#include <iostream>

int main()
{
  using namespace graph_basics;

  // Undirected graph:
  // 0 - 1
  // |   |
  // 2 - 3
  AdjList g = build_undirected(
      4,
      {
          {0, 1},
          {0, 2},
          {1, 3},
          {2, 3},
      });

  std::vector<int> order = bfs_order(g, 0);

  std::cout << "BFS order from node 0: ";
  for (int v : order)
  {
    std::cout << v << " ";
  }
  std::cout << "\n";

  return 0;
}
