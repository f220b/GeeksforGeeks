class Solution {
  public:
    using vi = vector<int>;
    using pii = pair<int, int>;
    int findMinCycle(vector<vector<vi>> &adj) {
      int n = adj.size();
      vector<array<int, 3>> edges;
      vector<vector<pii>> g(n);

      for (int u = 0; u < n; u++) {
        for (auto &e : adj[u]) {
          int v = e[0], w = e[1];
          if (u < v) {
            int id = edges.size();
            edges.push_back({u, v, w});
            g[u].push_back({v, id});
            g[v].push_back({u, id});
          }
        }
      }

      int ans = INT_MAX;
      for (int id = 0; id < (int)edges.size(); id++) {
        int src = edges[id][0], dst = edges[id][1], w = edges[id][2];

        vi dist(n, INT_MAX);
        priority_queue<pii, vector<pii>, greater<>> pq;
        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
          auto [d, x] = pq.top();
          pq.pop();
          if (d > dist[x])
            continue;
          if (x == dst)
            break;
          if (ans != INT_MAX && d + w >= ans)
            break;
          for (auto &[y, eid] : g[x]) {
            if (eid == id)
              continue;
            int nd = d + edges[eid][2];
            if (nd < dist[y]) {
              dist[y] = nd;
              pq.push({nd, y});
            }
          }
        }

        if (dist[dst] != INT_MAX)
          ans = min(ans, dist[dst] + w);
      }
      return ans;
    }
};