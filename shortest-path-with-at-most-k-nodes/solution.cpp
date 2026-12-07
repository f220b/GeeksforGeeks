class Solution {
  public:
    using vi = vector<int>;
    using vvi = vector<vi>;

    int findCheapestCost(int V, vvi &edges, int src, int dst, int k) {
      vi dist(V, INT_MAX);
      dist[src] = 0;

      for (int i = 0; i <= k; i++) {
        vi temp = dist;

        for (auto &edge : edges) {
          int u = edge[0];
          int v = edge[1];
          int w = edge[2];

          if (dist[u] != INT_MAX)
            temp[v] = min(temp[v], dist[u] + w);
        }

        dist = temp;
      }

      return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};