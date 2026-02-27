#include <graph_basics/graph_basics.hpp>

#include <cassert>
#include <stdexcept>
#include <vector>

static void test_build_and_bfs_order()
{
  using graph_basics::build_undirected;

  // Graph:
  // 0: 1,2
  // 1: 0,3
  // 2: 0,3
  // 3: 1,2,4
  // 4: 3
  const auto g = build_undirected(
      5,
      {
          {0, 1},
          {0, 2},
          {1, 3},
          {2, 3},
          {3, 4},
      });

  const std::vector<int> got = graph_basics::bfs_order(g, 0);

  // Deterministic given insertion order.
  // Start 0, discover 1 then 2, then from 1 discover 3, then from 3 discover 4.
  const std::vector<int> expected = {0, 1, 2, 3, 4};
  assert(got == expected);
}

static void test_bfs_distances()
{
  using graph_basics::build_undirected;

  const auto g = build_undirected(
      6,
      {
          {0, 1},
          {1, 2},
          {2, 3},
          {3, 4},
          // node 5 is isolated
      });

  const std::vector<int> d = graph_basics::bfs_distances(g, 0);
  assert(d.size() == 6);

  assert(d[0] == 0);
  assert(d[1] == 1);
  assert(d[2] == 2);
  assert(d[3] == 3);
  assert(d[4] == 4);
  assert(d[5] == -1);
}

static void test_dfs_order()
{
  using graph_basics::build_directed;

  // Directed graph:
  // 0 -> 1,2
  // 1 -> 3
  // 2 -> 3
  // 3 -> 4
  const auto g = build_directed(
      5,
      {
          {0, 1},
          {0, 2},
          {1, 3},
          {2, 3},
          {3, 4},
      });

  const std::vector<int> got = graph_basics::dfs_order(g, 0);

  // With neighbors (1,2) and reverse-push, DFS goes: 0,1,3,4,2
  // because 1 is visited before 2, and 3 is discovered from 1 first.
  const std::vector<int> expected = {0, 1, 3, 4, 2};
  assert(got == expected);
}

static void test_bounds_checking()
{
  using graph_basics::make_graph;

  auto g = make_graph(3);

  bool threw = false;
  try
  {
    graph_basics::add_directed_edge(g, 0, 99);
  }
  catch (const std::out_of_range &)
  {
    threw = true;
  }
  assert(threw);

  threw = false;
  try
  {
    (void)graph_basics::bfs_order(g, -1);
  }
  catch (const std::out_of_range &)
  {
    threw = true;
  }
  assert(threw);
}

int main()
{
  test_build_and_bfs_order();
  test_bfs_distances();
  test_dfs_order();
  test_bounds_checking();
  return 0;
}
