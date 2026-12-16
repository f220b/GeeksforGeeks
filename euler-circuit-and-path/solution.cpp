class Solution {
  public:
    int isEulerCircuit(vector<vector<int>> &adj) {
      int V = adj.size();

      int start = -1;
      for (int i = 0; i < V; i++) {
        if (!adj[i].empty()) {
          start = i;
          break;
        }
      }
      if (start == -1)
        return 2;

      vector<bool> visited(V, false);
      stack<int> st;
      st.push(start);
      visited[start] = true;
      while (!st.empty()) {
        int u = st.top();
        st.pop();
        for (int v : adj[u]) {
          if (!visited[v]) {
            visited[v] = true;
            st.push(v);
          }
        }
      }

      for (int i = 0; i < V; i++)
        if (!adj[i].empty() && !visited[i])
          return 0;

      int odd = 0;
      for (int i = 0; i < V; i++)
        if (adj[i].size() & 1)
          odd++;

      if (odd == 0)
        return 2;
      if (odd == 2)
        return 1;
      return 0;
    }
};