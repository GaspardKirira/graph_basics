/**
 * @file graph_basics.hpp
 * @brief Minimal graph primitives for adjacency-list graphs, with BFS and DFS utilities.
 *
 * This header provides a small set of deterministic helpers for common graph traversal tasks.
 * The graph is represented as an adjacency list: vector<vector<int>>.
 *
 * Determinism note:
 * Traversal order depends on the order of neighbors in the adjacency list.
 * If you build edges in a consistent order, BFS/DFS orders will be consistent.
 *
 * Requirements: C++17+
 */

#ifndef GRAPH_BASICS_GRAPH_BASICS_HPP
#define GRAPH_BASICS_GRAPH_BASICS_HPP

#include <algorithm>
#include <cstddef>
#include <queue>
#include <stack>
#include <stdexcept>
#include <utility>
#include <vector>

namespace graph_basics
{
  /**
   * @brief Adjacency-list graph type.
   *
   * Nodes are identified by integers in range [0, n).
   * Neighbors are stored as integers in the same range.
   */
  using AdjList = std::vector<std::vector<int>>;

  /**
   * @brief Validate a node index and throw std::out_of_range if invalid.
   * @param n Number of nodes.
   * @param v Node index to validate.
   */
  inline void validate_node_or_throw(std::size_t n, int v)
  {
    if (v < 0 || static_cast<std::size_t>(v) >= n)
    {
      throw std::out_of_range("graph_basics: node index out of range");
    }
  }

  /**
   * @brief Create an empty adjacency-list graph with n nodes.
   * @param n Number of nodes.
   * @return Graph with n nodes and no edges.
   */
  inline AdjList make_graph(std::size_t n)
  {
    return AdjList(n);
  }

  /**
   * @brief Add a directed edge u -> v (with bounds checking).
   * @param g Graph.
   * @param u Source node.
   * @param v Destination node.
   */
  inline void add_directed_edge(AdjList &g, int u, int v)
  {
    validate_node_or_throw(g.size(), u);
    validate_node_or_throw(g.size(), v);
    g[static_cast<std::size_t>(u)].push_back(v);
  }

  /**
   * @brief Add an undirected edge u <-> v (with bounds checking).
   * @param g Graph.
   * @param u First node.
   * @param v Second node.
   */
  inline void add_undirected_edge(AdjList &g, int u, int v)
  {
    add_directed_edge(g, u, v);
    add_directed_edge(g, v, u);
  }

  /**
   * @brief Build a directed graph from an edge list.
   * @param n Number of nodes.
   * @param edges List of directed edges (u, v).
   * @return Directed adjacency-list graph.
   */
  inline AdjList build_directed(std::size_t n, const std::vector<std::pair<int, int>> &edges)
  {
    AdjList g = make_graph(n);
    for (const auto &e : edges)
    {
      add_directed_edge(g, e.first, e.second);
    }
    return g;
  }

  /**
   * @brief Build an undirected graph from an edge list.
   * @param n Number of nodes.
   * @param edges List of undirected edges (u, v).
   * @return Undirected adjacency-list graph.
   */
  inline AdjList build_undirected(std::size_t n, const std::vector<std::pair<int, int>> &edges)
  {
    AdjList g = make_graph(n);
    for (const auto &e : edges)
    {
      add_undirected_edge(g, e.first, e.second);
    }
    return g;
  }

  /**
   * @brief Compute BFS traversal order starting from a node.
   * @param g Graph.
   * @param start Start node.
   * @return Vector of nodes in the order they are discovered.
   */
  inline std::vector<int> bfs_order(const AdjList &g, int start)
  {
    validate_node_or_throw(g.size(), start);

    std::vector<int> order;
    order.reserve(g.size());

    std::vector<unsigned char> visited(g.size(), 0);
    std::queue<int> q;

    visited[static_cast<std::size_t>(start)] = 1;
    q.push(start);

    while (!q.empty())
    {
      const int u = q.front();
      q.pop();

      order.push_back(u);

      const auto &nbrs = g[static_cast<std::size_t>(u)];
      for (int v : nbrs)
      {
        validate_node_or_throw(g.size(), v);
        const std::size_t vi = static_cast<std::size_t>(v);
        if (!visited[vi])
        {
          visited[vi] = 1;
          q.push(v);
        }
      }
    }

    return order;
  }

  /**
   * @brief Compute BFS shortest-path distances (in edges) from start.
   *
   * Unreachable nodes have distance -1.
   *
   * @param g Graph.
   * @param start Start node.
   * @return distances vector of size g.size().
   */
  inline std::vector<int> bfs_distances(const AdjList &g, int start)
  {
    validate_node_or_throw(g.size(), start);

    std::vector<int> dist(g.size(), -1);
    std::queue<int> q;

    dist[static_cast<std::size_t>(start)] = 0;
    q.push(start);

    while (!q.empty())
    {
      const int u = q.front();
      q.pop();

      const int du = dist[static_cast<std::size_t>(u)];
      const auto &nbrs = g[static_cast<std::size_t>(u)];
      for (int v : nbrs)
      {
        validate_node_or_throw(g.size(), v);
        const std::size_t vi = static_cast<std::size_t>(v);
        if (dist[vi] == -1)
        {
          dist[vi] = du + 1;
          q.push(v);
        }
      }
    }

    return dist;
  }

  /**
   * @brief Compute DFS traversal order starting from a node (iterative).
   *
   * This version mimics recursive DFS "preorder" while remaining iterative:
   * it pushes neighbors in reverse order so the first neighbor is processed first.
   *
   * @param g Graph.
   * @param start Start node.
   * @return Vector of nodes in the order they are first visited.
   */
  inline std::vector<int> dfs_order(const AdjList &g, int start)
  {
    validate_node_or_throw(g.size(), start);

    std::vector<int> order;
    order.reserve(g.size());

    std::vector<unsigned char> visited(g.size(), 0);
    std::stack<int> st;
    st.push(start);

    while (!st.empty())
    {
      const int u = st.top();
      st.pop();

      const std::size_t ui = static_cast<std::size_t>(u);
      if (visited[ui])
      {
        continue;
      }

      visited[ui] = 1;
      order.push_back(u);

      const auto &nbrs = g[ui];
      for (auto it = nbrs.rbegin(); it != nbrs.rend(); ++it)
      {
        const int v = *it;
        validate_node_or_throw(g.size(), v);
        const std::size_t vi = static_cast<std::size_t>(v);
        if (!visited[vi])
        {
          st.push(v);
        }
      }
    }

    return order;
  }

} // namespace graph_basics

#endif // GRAPH_BASICS_GRAPH_BASICS_HPP
