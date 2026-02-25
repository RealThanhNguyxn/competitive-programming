class Solution {
public:
    // Helper function to perform DFS and find if the component is a cycle
    bool dfs(vector<vector<int>>& adj, int node, int parent, vector<int>& vis,
             int& count) {
        vis[node] = 1;
        count++;
        for (int neighbor : adj[node]) {
            if (!vis[neighbor]) {
                if (dfs(adj, neighbor, node, vis, count))
                    return true; // Cycle detected
            } else if (neighbor != parent) {
                // If visited and not the parent, it's a cycle
                return true;
            }
        }
        return false;
    }

    long long maxScore(int n, vector<vector<int>>& edges) {
        // Step 1: Build adjacency list
        vector<vector<int>> adj(n);
        for (auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        vector<int> vis(n, 0);
        multiset<pair<int, int>> components;
        long long totalScore = 0;
        int nodeValue = 1; // Start assigning values from 1

        // Step 2: Identify all components (cycle or linear) using DFS
        for (int i = 0; i < n; ++i) {
            if (vis[i] == 0) {
                int nodeCount = 0;
                bool isCycle =
                    dfs(adj, i, -1, vis, nodeCount); // DFS to detect cycles
                components.insert(
                    {isCycle, nodeCount}); // Insert into set: cycle or linear,
                                           // node count
            }
        }

        // Step 3: Assign values and calculate the total score
        for (auto& [isCycle, count] : components) {
            if (count < 2) {
                nodeValue++;
                continue; // Skip single-node components}
            }
                // Step 4: Assign values optimally
                vector<int> assigned(count);
                int left = 0, right = count - 1;
                for (int i = 0; i < count; ++i) {
                    if (i % 2 == 0) {
                        assigned[left++] = nodeValue++;
                    } else {
                        assigned[right--] = nodeValue++;
                    }
                }

                // Step 5: Calculate the score based on edge products
                if (isCycle) {
                    // For cycles, handle the circular nature of connections
                    for (int i = 0; i < count; ++i) {
                        int a = assigned[i];
                        int b = assigned[(i + 1) % count]; // Circular behavior
                        totalScore += 1LL * a * b;
                    }
                } else {
                    // For linear components, connect the nodes in a straight
                    // line
                    for (int i = 0; i < count - 1; ++i) {
                        int a = assigned[i];
                        int b = assigned[i + 1];
                        totalScore += 1LL * a * b;
                    }
                }
            }

            return totalScore;
        }
    };
