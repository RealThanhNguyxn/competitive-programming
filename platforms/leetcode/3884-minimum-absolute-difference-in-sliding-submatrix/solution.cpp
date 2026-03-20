class Solution {
public:
    vector<vector<int>> minAbsDiff(vector<vector<int>>& grid, int box) {
        int h = grid.size(), w = grid[0].size();
        vector<vector<int>> zulu(h - box + 1, vector<int>(w - box + 1, 0));
        
        for (int alpha = 0; alpha <= h - box; ++alpha) {
            for (int beta = 0; beta <= w - box; ++beta) {
                vector<int> stash;

                for (int dx = 0; dx < box; ++dx) {
                    for (int dy = 0; dy < box; ++dy) {
                        stash.push_back(grid[alpha + dx][beta + dy]);
                    }
                }

                sort(stash.begin(), stash.end());

                int delta = INT_MAX;
                for (int i = 1; i < stash.size(); ++i) {
                    if (stash[i] != stash[i - 1]) {
                        delta = min(delta, stash[i] - stash[i - 1]);
                    }
                }

                zulu[alpha][beta] = delta == INT_MAX ? 0 : delta;
            }
        }

        return zulu;
    }
};
