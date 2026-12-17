class Solution {
    using vi = vector<int>;
    vi parent, rnk;

    int find(int x) {
      while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
      }
      return x;
    }

    bool unite(int a, int b) {
      a = find(a);
      b = find(b);
      if (a == b)
        return false;
      if (rnk[a] < rnk[b])
        swap(a, b);
      parent[b] = a;
      if (rnk[a] == rnk[b])
        rnk[a]++;
      return true;
    }

  public:
    bool isTree(int V, vector<vi> &edges) {
      if ((int)edges.size() != V - 1)
        return false;

      parent.resize(V);
      rnk.assign(V, 0);
      for (int i = 0; i < V; i++)
        parent[i] = i;

      for (auto &e : edges) {
        if (!unite(e[0], e[1]))
          return false;
      }
      return true;
    }
};