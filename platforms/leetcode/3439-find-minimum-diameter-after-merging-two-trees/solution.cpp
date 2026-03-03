class Solution {
public:
    unordered_map<int,vector<int>> buildadj(vector<vector<int>>& edges){
        unordered_map<int,vector<int>> adj;
        for(auto &e: edges){
            int u = e[0];
            int v = e[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        
        return adj;
    }

    pair<int,int> BFS(unordered_map<int,vector<int>>& adj, int source){
        queue<int> q;
        q.push(source);

        unordered_map<int,bool> visited;
        visited[source] = true;

        int farthestNode = source;
        int distance = 0;
        while(!q.empty()){
            int n = q.size();   // nodes in current level

            while(n--){
                int curr = q.front();
                q.pop();

                farthestNode = curr;

                for(auto& nbr : adj[curr]){
                    if(!visited[nbr]){
                        visited[nbr] = true;
                        q.push(nbr);
                    }
                }
            }
            if(!q.empty())
                distance++;
        }

        return {farthestNode, distance};
    }  

    int findDiameter(unordered_map<int,vector<int>>& adj){
        // step-1 find farthest node from random node
        auto [farthestNode, dist] = BFS(adj,0);
        
        // step-2 farthest node we got is farthest end of diameter
        // step-3 find the farthest node we got above, that will be the other end of the diameter
        auto [otherEnd,diameter] = BFS(adj,farthestNode);

        return diameter;
    }

    int minimumDiameterAfterMerge(vector<vector<int>>& edges1, vector<vector<int>>& edges2) {
        unordered_map<int,vector<int>> adj1 = buildadj(edges1);
        unordered_map<int,vector<int>> adj2 = buildadj(edges2);

        int d1 = findDiameter(adj1);
        int d2 = findDiameter(adj2);
        int combined = (d1 + 1)/2 + (d2 + 1)/2 + 1;

        return max({d1,d2,combined});
    }
};
