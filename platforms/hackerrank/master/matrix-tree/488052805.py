import sys

MOD = 1000000007


def solve(n, weights, adjacency):
    # M = A * diag(c) * A^T where A(x, y) = 1 if y is an ancestor
    # of x and c_v = W_v - W_parent(v). Since det(A) = 1, the
    # determinant is the product of all c_v.
    parent = [0] * (n + 1)
    order = [1]
    parent[1] = -1
    for node in order:
        for neighbour in adjacency[node]:
            if neighbour != parent[node]:
                parent[neighbour] = node
                order.append(neighbour)
    answer = 1
    for node in range(1, n + 1):
        parent_weight = weights[parent[node]] if parent[node] > 0 else 0
        answer = answer * ((weights[node] - parent_weight) % MOD) % MOD
    return answer


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    n = data[0]
    weights = [0] + data[1:1 + n]
    adjacency = [[] for _ in range(n + 1)]
    pos = 1 + n
    for _ in range(n - 1):
        x, y = data[pos], data[pos + 1]
        pos += 2
        adjacency[x].append(y)
        adjacency[y].append(x)
    sys.stdout.write(str(solve(n, weights, adjacency)))


if __name__ == '__main__':
    main()
