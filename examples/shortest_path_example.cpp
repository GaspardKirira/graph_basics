#include <graph_basics/graph_basics.hpp>
#include <iostream>

int main()
{
  using namespace graph_basics;

  // Linear chain: 0 - 1 - 2 - 3 - 4
  AdjList g = build_undirected(
      5,
      {
          {0, 1},
          {1, 2},
          {2, 3},
          {3, 4},
      });

  std::vector<int> dist = bfs_distances(g, 0);

  std::cout << "Shortest path distances from node 0:\n";
  for (std::size_t i = 0; i < dist.size(); ++i)
  {
    std::cout << "  node " << i << " -> " << dist[i] << "\n";
  }

  return 0;
}
