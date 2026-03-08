#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

class Solution {
public:
    int leastBricks(vector<vector<int>>& wall) {
        // Change the key from int to long long to handle massive prefix sums
        unordered_map<long long, int> edge_counts;
        int max_edges = 0;
        
        for (const auto& row : wall) {
            long long prefix_sum = 0; // Upgrade to long long here too
            
            for (int i = 0; i < row.size() - 1; ++i) {
                prefix_sum += row[i];
                edge_counts[prefix_sum]++;
                max_edges = max(max_edges, edge_counts[prefix_sum]);
            }
        }
        
        return wall.size() - max_edges;
    }
};
