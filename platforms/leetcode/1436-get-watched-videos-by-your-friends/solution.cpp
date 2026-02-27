class Solution {
public:
    vector<string> watchedVideosByFriends(
        vector<vector<string>>& watchedVideos,
        vector<vector<int>>& friends,
        int id,
        int level
    ) {
        int n = friends.size();
        vector<bool> visited(n, false);
        queue<int> q;
        
        // Start BFS from the given person id
        visited[id] = true;
        q.push(id);
        
        // BFS exactly `level` times
        for (int i = 0; i < level; i++) {
            int sz = q.size();
            while (sz--) {
                int u = q.front();
                q.pop();
                for (int v : friends[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        q.push(v);
                    }
                }
            }
        }
        
        // Count frequencies of videos watched by friends at target level
        unordered_map<string, int> freq;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto &video : watchedVideos[u]) {
                freq[video]++;
            }
        }
        
        // Sort results by (frequency asc, name lexicographically)
        vector<string> result;
        result.reserve(freq.size());
        for (auto &p : freq) {
            result.push_back(p.first);
        }
        sort(result.begin(), result.end(), [&](const string &a, const string &b) {
            if (freq[a] == freq[b]) return a < b;
            return freq[a] < freq[b];
        });
        
        return result;
    }
};
