class Solution:
    def minOperationsQueries(self, n, edges, queries):
        # Step 1: Build the adjacency list representation of the graph
        graph = defaultdict(list)
        for u, v, w in edges:
            graph[u].append((v, w))  # Add edge from u to v with weight w
            graph[v].append((u, w))  # Add edge from v to u with weight w (undirected graph)

        # Step 2: Prepare queries to find the Lowest Common Ancestor (LCA)
        m = len(queries)  # Number of queries
        query = defaultdict(list)  # Stores query pairs for each node
        for i, (u, v) in enumerate(queries):
            query[u].append((v, i))  # Add query for node u
            if u != v:
                query[v].append((u, i))  # Add reverse query for node v if u != v

        # Step 3: Initialize Disjoint Set Union (DSU) for Tarjan's algorithm
        parent = list(range(n))  # Parent array for DSU

        def find(x):
            # Path compression to efficiently find the root of a set
            if x != parent[x]:
                parent[x] = find(parent[x])
            return parent[x]

        # Step 4: Prepare arrays for weight counts and LCA results
        cnt = [[0] * 27 for _ in range(n)]  # Frequency of weights from root to each node
        path = [0] * 27  # Temporary array for path weight frequencies
        lca = [0] * m  # Stores the LCA for each query
        color = [0] * n  # Visitation state: 0 - not visited, 1 - visiting, 2 - visited

        # Step 5: Define Tarjan's LCA algorithm
        def tarjan(cur, pre):
            # Store the weight frequency up to the current node
            cnt[cur] = path[:]
            color[cur] = 1  # Mark node as visiting

            # Traverse all adjacent nodes
            for child, w in graph[cur]:
                if color[child] != 0:  # Skip visited nodes
                    continue
                path[w] += 1  # Increment the weight count
                tarjan(child, cur)  # Recur for the child node
                path[w] -= 1  # Decrement the weight count after recursion
                parent[child] = cur  # Union: Set the parent of the child as the current node

            # Process queries for the current node
            for node, idx in query[cur]:
                # If the other node in the query is either the current node or already visited
                if node == cur or color[node] == 2:
                    lca[idx] = find(node)  # Find the LCA of the two nodes

            color[cur] = 2  # Mark node as fully visited

        # Start Tarjan's LCA algorithm from the root node (assumed to be 0)
        tarjan(0, -1)

        # Step 6: Compute the result for each query
        result = []
        for i, (u, v) in enumerate(queries):
            total_edges, max_frequency = 0, 0
            # Calculate the total and maximum frequency for each weight
            for j in range(1, 27):
                # Number of edges of weight j in the path between u and v
                current_count = cnt[u][j] + cnt[v][j] - 2 * cnt[lca[i]][j]
                total_edges += current_count  # Add to total edge count
                max_frequency = max(max_frequency, current_count)  # Track the maximum frequency
            # The result is the total edges minus the most frequent weight count
            result.append(total_edges - max_frequency)

        return result
