using vi = vector<int>;
using ll = long long;

class Solution {
  public:
    vi shortestPath(vector<vector<vi>> &adj, int src, int dest) {
      int V = adj.size();
      const ll INF = LLONG_MAX;
      vector<ll> d(V + 1, INF);

      // Dijkstra from dest
      priority_queue<pair<ll, int>, vector<pair<ll, int>>,
                     greater<pair<ll, int>>>
          pq;
      d[dest] = 0;
      pq.push({0, dest});
      while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du > d[u])
          continue;
        for (auto &e : adj[u - 1]) {
          int v = e[0];
          ll w = e[1];
          if (du + w < d[v]) {
            d[v] = du + w;
            pq.push({d[v], v});
          }
        }
      }

      if (d[src] == INF)
        return {-1};

      // Greedy walk: smallest next vertex that stays on a shortest path
      vi path = {src};
      int u = src;
      while (u != dest) {
        int best = INT_MAX;
        for (auto &e : adj[u - 1]) {
          int v = e[0];
          ll w = e[1];
          if (d[v] != INF && d[v] + w == d[u] && v < best)
            best = v;
        }
        u = best;
        path.push_back(u);
      }
      return path;
    }
};