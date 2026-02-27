class Solution {
public:
    int numBusesToDestination(vector<vector<int>>& routes, int source, int target) {
        if (source == target) return 0;
        
        // Map from each stop -> list of buses that serve that stop
        unordered_map<int, vector<int>> stopToBuses;
        for (int bus = 0; bus < routes.size(); ++bus) {
            for (int stop : routes[bus]) {
                stopToBuses[stop].push_back(bus);
            }
        }
        
        // BFS queue: store stops
        queue<int> q;
        q.push(source);
        
        // Track visited buses so we don't board the same bus twice
        vector<bool> usedBus(routes.size(), false);
        
        // Track visited stops
        unordered_set<int> visitedStops;
        visitedStops.insert(source);
        
        int busesTaken = 0;  // number of buses used so far
        
        while (!q.empty()) {
            int sz = q.size();
            busesTaken++;
            
            while (sz--) {
                int stop = q.front();
                q.pop();
                
                // For every bus that goes through this stop
                for (int bus : stopToBuses[stop]) {
                    
                    if (usedBus[bus]) continue;  // already used this bus
                    usedBus[bus] = true;
                    
                    // From this bus, we can reach all its stops
                    for (int nextStop : routes[bus]) {
                        
                        if (nextStop == target) {
                            return busesTaken;
                        }
                        
                        if (!visitedStops.count(nextStop)) {
                            visitedStops.insert(nextStop);
                            q.push(nextStop);
                        }
                    }
                }
            }
        }
        
        return -1;  // can't reach target
    }
};
