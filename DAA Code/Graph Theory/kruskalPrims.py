
# Now for the Python versions of both algorithms:

# Kruskal's Algorithm in Python:
class DisjointSetUnion:
    def __init__(self, n):
        self.parent = list(range(n))
        self.rank = [0] * n

    def find(self, u):
        if u != self.parent[u]:
            self.parent[u] = self.find(self.parent[u])
        return self.parent[u]

    def union(self, u, v):
        root_u = self.find(u)
        root_v = self.find(v)
        if root_u != root_v:
            if self.rank[root_u] > self.rank[root_v]:
                self.parent[root_v] = root_u
            elif self.rank[root_u] < self.rank[root_v]:
                self.parent[root_u] = root_v
            else:
                self.parent[root_v] = root_u
                self.rank[root_u] += 1


def kruskal_mst(n, edges):
    dsu = DisjointSetUnion(n)
    mst = []
    edges.sort(key=lambda x: x[2])
    mst_weight = 0

    for u, v, weight in edges:
        if dsu.find(u) != dsu.find(v):
            dsu.union(u, v)
            mst.append((u, v, weight))
            mst_weight += weight

    print("Edges in the MST:")
    for u, v, weight in mst:
        print(f"{u} - {v} : {weight}")
    print(f"Total weight of MST: {mst_weight}")


# Sample Input for Kruskal's Python Version
n = 4
edges = [
    (0, 1, 10),
    (0, 2, 6),
    (0, 3, 5),
    (1, 3, 15),
    (2, 3, 4)
]
kruskal_mst(n, edges)

# Prim's Algorithm in Python:
import heapq

def prim_mst(n, adj):
    pq = [(0, 0)]  # (weight, node)
    in_mst = [False] * n
    key = [float('inf')] * n
    key[0] = 0
    parent = [-1] * n
    mst_weight = 0

    while pq:
        weight, u = heapq.heappop(pq)
        if in_mst[u]:
            continue

        in_mst[u] = True
        mst_weight += weight

        for v, w in adj[u]:
            if not in_mst[v] and w < key[v]:
                key[v] = w
                heapq.heappush(pq, (w, v))
                parent[v] = u

    print("Edges in the MST:")
    for i in range(1, n):
        print(f"{parent[i]} - {i} : {key[i]}")
    print(f"Total weight of MST: {mst_weight}")


# Sample Input for Prim's Python Version
n = 5
adj = [
    [(1, 2), (3, 6)],
    [(0, 2), (2, 3), (3, 8), (4, 5)],
    [(1, 3), (4, 7)],
    [(0, 6), (1, 8)],
    [(1, 5), (2, 7)]
]
prim_mst(n, adj)

# Output for both versions should match the C++ versions.
# Kruskal's Output:
# Edges in the MST:
# 2 - 3 : 4
# 0 - 3 : 5
# 0 - 1 : 10
# Total weight of MST: 19

# Prim's Output:
# Edges in the MST:
# 0 - 1 : 2
# 1 - 2 : 3
# 1 - 4 : 5
# 0 - 3 : 6
# Total weight of MST: 16
