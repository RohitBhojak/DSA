#include <bits/stdc++.h>

using namespace std;
using vi = vector<int>;
using pii = pair<int, int>;

class TreeDistances
{
  int n;
  vector<vi> adj;      // adjacency list
  vector<pii> maxLen1; // Max length path
  vector<pii> maxLen2; // Max length path from a different node/direction

  // Helper function to update maxLen arrays as max and 2nd max lengths
  void update(int node, pii offer)
  {
    if (offer > maxLen1[node])
    {
      maxLen2[node] = maxLen1[node];
      maxLen1[node] = offer;
    }
    else if (offer > maxLen2[node])
    {
      maxLen2[node] = offer;
    }
  }

  // First dfs, that updates node lengths using paths from child nodes
  void bottomUp(int node, int parent)
  {
    for (int child : adj[node])
    {
      if (child == parent)
        continue;
      bottomUp(child, node);
      update(node, {maxLen1[child].first + 1, child});
    }
  }

  // Second dfs, that updates node lengths using paths from parent nodes
  void topDown(int node, int parent)
  {
    for (int child : adj[node])
    {
      if (child == parent)
        continue;
      // If max length path goes through the child, use other path
      if (child == maxLen1[node].second)
        update(child, {maxLen2[node].first + 1, node});
      else
        update(child, {maxLen1[node].first + 1, node});
      topDown(child, node);
    }
  }

public:
  TreeDistances(vector<vi> &adj)
  {
    n = adj.size();
    this->adj = adj;
    maxLen1.assign(n, {0, 0});
    maxLen2.assign(n, {0, 0});
  }

  vi maxLength()
  {
    // Arbitrarily rooting node 1
    bottomUp(1, -1);
    topDown(1, -1);

    vi result(n);
    for (int i = 1; i < n; i++)
      result[i] = maxLen1[i].first;
    return result;
  }
};