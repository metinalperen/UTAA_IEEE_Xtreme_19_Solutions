import sys
import heapq


class DisjointSet:

    __slots__ = ("parent", "size")

    def __init__(self, n: int) -> None:
        self.parent = list(range(n + 1))
        self.size = [1] * (n + 1)

    def find(self, x: int) -> int:
        while self.parent[x] != x:
            self.parent[x] = self.parent[self.parent[x]]
            x = self.parent[x]
        return x

    def union(self, a: int, b: int) -> bool:
        ra = self.find(a)
        rb = self.find(b)
        if ra == rb:
            return False
        if self.size[ra] < self.size[rb]:
            ra, rb = rb, ra
        self.parent[rb] = ra
        self.size[ra] += self.size[rb]
        return True

    def connected(self, a: int, b: int) -> bool:
        return self.find(a) == self.find(b)


def solve() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    t = next(it)
    results = []

    for _ in range(t):
        n = next(it)
        m = next(it)
        edges = []
        adjacency = [[] for _ in range(n + 1)]

        for _ in range(m):
            u = next(it)
            v = next(it)
            w = next(it)
            r = next(it)
            edges.append((u, v, w, r))
            adjacency[u].append((v, w, r))
            adjacency[v].append((u, w, r))

        dsu = DisjointSet(n)
        min_risk = -1
        for u, v, _, risk in sorted(edges, key=lambda item: item[3]):
            dsu.union(u, v)
            if dsu.connected(1, n):
                min_risk = risk
                break

        if min_risk == -1:
            results.append("-1")
            continue

        inf = 10 ** 30
        dist = [inf] * (n + 1)
        dist[1] = 0
        heap = [(0, 1)]

        while heap:
            current_time, node = heapq.heappop(heap)
            if current_time > dist[node]:
                continue
            if node == n:
                break
            for neighbor, time_cost, risk in adjacency[node]:
                if risk > min_risk:
                    continue
                new_time = current_time + time_cost
                if new_time < dist[neighbor]:
                    dist[neighbor] = new_time
                    heapq.heappush(heap, (new_time, neighbor))

        results.append(f"{min_risk} {dist[n]}")

    sys.stdout.write("\n".join(results))


if __name__ == "__main__":
    solve()
