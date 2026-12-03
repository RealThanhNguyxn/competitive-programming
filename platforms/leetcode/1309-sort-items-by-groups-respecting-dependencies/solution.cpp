class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Give every ungrouped item its own group,
        // so each item belongs to exactly one group.
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> groupGraph(m);
        vector<int> groupIndegree(m, 0);
        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        for (int i = 0; i < n; i++) {
            for (int before : beforeItems[i]) {
                itemGraph[before].push_back(i);
                itemIndegree[i]++;

                if (group[before] != group[i]) {
                    groupGraph[group[before]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> groupOrder = topologicalSort(groupGraph, groupIndegree);
        vector<int> itemOrder = topologicalSort(itemGraph, itemIndegree);

        if (groupOrder.empty() || itemOrder.empty()) {
            return {};
        }

        vector<vector<int>> itemsInGroup(m);
        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }

        vector<int> answer;
        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                answer.push_back(item);
            }
        }

        return answer;
    }

private:
    vector<int> topologicalSort(const vector<vector<int>>& graph, vector<int> indegree) {
        int n = (int)indegree.size();
        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            order.push_back(node);

            for (int next : graph[node]) {
                if (--indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        return (int)order.size() == n ? order : vector<int>{};
    }
};
