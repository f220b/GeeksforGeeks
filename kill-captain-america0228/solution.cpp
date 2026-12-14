class Solution {
  public:
    int reachableRooms(int n, vector<vector<int>> &gates) {
      vector<vector<int>> adj(n + 1), radj(n + 1);
      for (auto &g : gates) {
        adj[g[0]].push_back(g[1]);
        radj[g[1]].push_back(g[0]);
      }

      vector<int> order;
      order.reserve(n);
      vector<char> vis(n + 1, 0);
      vector<int> idx(n + 1, 0);
      for (int s = 1; s <= n; s++) {
        if (vis[s])
          continue;
        vector<int> st = {s};
        vis[s] = 1;
        while (!st.empty()) {
          int u = st.back();
          if (idx[u] < (int)adj[u].size()) {
            int v = adj[u][idx[u]++];
            if (!vis[v]) {
              vis[v] = 1;
              st.push_back(v);
            }
          } else {
            order.push_back(u);
            st.pop_back();
          }
        }
      }

      vector<int> comp(n + 1, -1);
      int c = 0;
      for (int i = n - 1; i >= 0; i--) {
        int s = order[i];
        if (comp[s] != -1)
          continue;
        vector<int> st = {s};
        comp[s] = c;
        while (!st.empty()) {
          int u = st.back();
          st.pop_back();
          for (int v : radj[u])
            if (comp[v] == -1) {
              comp[v] = c;
              st.push_back(v);
            }
        }
        c++;
      }

      vector<int> size(c, 0);
      vector<char> hasOut(c, 0);
      for (int u = 1; u <= n; u++) {
        size[comp[u]]++;
        for (int v : adj[u])
          if (comp[u] != comp[v])
            hasOut[comp[u]] = 1;
      }

      int sink = -1;
      for (int i = 0; i < c; i++) {
        if (!hasOut[i]) {
          if (sink != -1)
            return 0;
          sink = i;
        }
      }
      return size[sink];
    }
};