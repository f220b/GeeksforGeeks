from collections import deque

class Solution:
    def minEdges(self, adj: list[list[int]], u: int, v: int) -> int:
        q = deque([(u, 0)])
        vis = [False] * len(adj)
        vis[u] = True

        while q:
            node, dist = q.popleft()

            if node == v:
                return dist

            for nei in adj[node]:
                if not vis[nei]:
                    vis[nei] = True
                    q.append((nei, dist + 1))

        return -1