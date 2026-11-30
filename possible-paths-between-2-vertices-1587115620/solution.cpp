class Solution {
public:
    int countPaths(vector<vector<int>> &adj, int u, int v) {
        const int MOD = 1e9 + 7;
        int n = adj.size();

        vector<int> dp(n, 0);
        dp[v] = 1;

        vector<int> indegree(n, 0);

        for (int i = 0; i < n; i++) {
            for (int node : adj[i]) {
                indegree[node]++;
            }
        }

        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> topo;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            topo.push_back(node);

            for (int it : adj[node]) {
                if (--indegree[it] == 0)
                    q.push(it);
            }
        }

        reverse(topo.begin(), topo.end());

        for (int node : topo) {
            if (node == v) continue;

            for (int it : adj[node]) {
                dp[node] = (dp[node] + dp[it]) % MOD;
            }
        }

        return dp[u];
    }
};