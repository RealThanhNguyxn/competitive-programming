class Solution {
    public:
    int magnificentSets(int n, vector<vector<int>>& edges) {
    vector<vector<int>> graph(n);
    for (auto& edge : edges) {
    int first = edge[0] - 1;
    int second = edge[1] - 1;
    graph[first].push_back(second);
    graph[second].push_back(first);
    }
    vector<int> color(n, -1);
    vector<int> component;
    vector<int> distance(n);
    queue<int> bfs;
    int totalGroups = 0;
    for (int start = 0; start < n; ++start) {
    if (color[start] != -1) {
    continue;
    }
    component.clear();
    color[start] = 0;
    bfs.push(start);
    while (!bfs.empty()) {
    int node = bfs.front();
    bfs.pop();
    component.push_back(node);
    for (int neighbor : graph[node]) {
    if (color[neighbor] == -1) {
    color[neighbor] = color[node] ^ 1;
    bfs.push(neighbor);
    } else if (color[neighbor] == color[node]) {
    return -1;
    }
    }
    }
    int diameter = 0;
    for (int source : component) {
    fill(distance.begin(), distance.end(), -1);
    distance[source] = 0;
    bfs.push(source);
    while (!bfs.empty()) {
    int node = bfs.front();
    bfs.pop();
    diameter = max(diameter, distance[node]);
    for (int neighbor : graph[node]) {
    if (distance[neighbor] == -1) {
    distance[neighbor] = distance[node] + 1;
    bfs.push(neighbor);
    }
    }
    }
    }
    totalGroups += diameter + 1;
    }
    return totalGroups;
    }
    };
