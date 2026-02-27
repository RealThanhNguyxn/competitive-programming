class Solution {
public:
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<vector<int>> result;
        vector<int> path;
        
        function<void(int)> dfs = [&](int u) {
            path.push_back(u);
            if (u == n - 1) {
                result.push_back(path);
            } else {
                for (auto &v : graph[u]) {
                    dfs(v);
                }
            }
            path.pop_back();
        };
        
        dfs(0);
        return result;
    }
};
