class Solution {
    public:
    vector<int> maxSubgraphScore(int n, vector<vector<int>>& edges, vector<int>& good) {
    vector<vector<int>> graph(n);
    for (auto& edge : edges) {
    graph[edge[0]].push_back(edge[1]);
    graph[edge[1]].push_back(edge[0]);
    }
    vector<int> parent(n, -1);
    vector<int> order;
    order.reserve(n);
    vector<int> stack;
    stack.push_back(0);
    parent[0] = 0;
    while (!stack.empty()) {
    int node = stack.back();
    stack.pop_back();
    order.push_back(node);
    for (int neighbor : graph[node]) {
    if (parent[neighbor] == -1) {
    parent[neighbor] = node;
    stack.push_back(neighbor);
    }
    }
    }
    vector<int> downward(n);
    for (int index = int(order.size()) - 1; index >= 0; --index) {
    int node = order[index];
    int total = good[node] == 1 ? 1 : -1;
    for (int neighbor : graph[node]) {
    if (parent[neighbor] == node) {
    total += max(0, downward[neighbor]);
    }
    }
    downward[node] = total;
    }
    vector<int> answer(n);
    vector<int> fromParent(n, 0);
    for (int index = 0; index < int(order.size()); ++index) {
    int node = order[index];
    answer[node] = downward[node] + max(0, fromParent[node]);
    for (int neighbor : graph[node]) {
    if (parent[neighbor] == node) {
    fromParent[neighbor] = answer[node] - max(0, downward[neighbor]);
    }
    }
    }
    return answer;
    }
    };
