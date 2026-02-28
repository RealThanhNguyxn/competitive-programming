class Solution {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n);
        vector<bool> visited(n, false);

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                queue<int> q;
                q.push(i);
                visited[i] = true;
                color[i] = 0;

                while (!q.empty()) {
                    auto node = q.front();
                    q.pop();

                    for (auto nbr : graph[node]) {
                        if (!visited[nbr]) {
                            visited[nbr] = true;
                            color[nbr] = !color[node];
                            q.push(nbr);
                        } 
                        else if (color[nbr] == color[node]) {
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    }
};
