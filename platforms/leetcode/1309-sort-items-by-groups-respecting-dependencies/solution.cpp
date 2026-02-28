class Solution {
public:
    // TOPO Sort blackbox (return true if valid else false)
    bool solve(int curr, vector<int> &topo, vector<int> &vis, vector<int> &dfsvis, vector<vector<int>> &adj) {
        if(dfsvis[curr]) return false;
        if(vis[curr]) return true;

        vis[curr] = true;
        dfsvis[curr] = true;

        for(auto &i : adj[curr]) {
            bool valid = solve(i, topo, vis, dfsvis, adj);
            if(!valid) return valid;
        }
        dfsvis[curr] = false;
        topo.push_back(curr);
        return true;
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int grp = m;
        // add a separate groups for -1 group
        for(auto &i : group) {
            if(i == -1) {
                i = grp++;
            }
        }

        vector<set<int>> adj(grp + 1, set<int> ());
        vector<vector<int>> nodes(n + 1, vector<int> ());
        
        // create two adj lists
        // one for group -> group and second for node -> node
        for(int i = 0; i < n; i++) {
            int v = group[i];
            for(auto &j : beforeItems[i]) {
                int u = group[j];
                adj[u].insert(v);
                nodes[j].push_back(i);
            }
        }

        // remove self dependencies and redundant groups for group's adj list
        vector<vector<int>> grpadj(grp + 1, vector<int>());
        for(int i = 0; i < grp; i++) {
            if(adj[i].find(i) != adj[i].end())
                adj[i].erase(adj[i].find(i));
            grpadj[i] = vector<int>(adj[i].begin(), adj[i].end());
        }

        // Sort Groups
        // like group 1 should be before group 2 ...
        bool valid = true;
        vector<int> topo, vis(grp), dfsvis(grp);
        for(int i = 0; i < grp; i++) {
            valid &= solve(i, topo, vis, dfsvis, grpadj);
        }
        vector<int> res;

        // if cyclic dep for groups return {}
        if(!valid)
            return res;

        reverse(topo.begin(), topo.end());

        // sort actual nodes without considering their groups
        // used to sort nodes for a single group
        // for eg : node 1 should be before node 2 and both nodes are of same group
        vector<int> nodesTopo;
        vector<int> nodesVis(n), nodesDfsVis(n);
        for(int i = 0; i < n; i++) {
            valid &= solve(i, nodesTopo, nodesVis, nodesDfsVis, nodes);
        }
        if(!valid)
            return res;
        reverse(nodesTopo.begin(), nodesTopo.end());

        // add group to node mapping for nodes present in topo sort
        // iterating on toposort of nodes instead of 0->n-1 will keep node sorted 
        // for the same group
        // eg: 1 should be before 2, group of both is 0 so mapping is
        // group 0 : [1, 2, .....]
        unordered_map<int, vector<int>> mp;
        for(auto &i : nodesTopo) {
            mp[group[i]].push_back(i);
        }
        
        // for sorted groups expand all the nodes
        // nodes are already in sorted order
        for(auto &i : topo) {
            for(auto &j : mp[i]) {
                res.push_back(j);
            }
        }
        return res;
    }
};
