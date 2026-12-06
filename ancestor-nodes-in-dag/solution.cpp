class Solution {
public:
    vector<vector<int>> findAncestors(vector<vector<int>> &adj) {
        int n = adj.size();
        vector<vector<int>> ans(n);

        for (int u = 0; u < n; u++) {
            queue<int> q;
            vector<bool> vis(n, false);

            q.push(u);
            vis[u] = true;

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                for (int v : adj[node]) {
                    if (!vis[v]) {
                        vis[v] = true;
                        ans[v].push_back(u);
                        q.push(v);
                    }
                }
            }
        }

        return ans;
    }
};