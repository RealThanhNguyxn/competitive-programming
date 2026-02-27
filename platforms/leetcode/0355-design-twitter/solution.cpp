class Twitter {
private:
    int timeStamp;
    unordered_map<int, vector<pair<int,int>>> tweets; 
    unordered_map<int, unordered_set<int>> follows;

public:
    Twitter() {
        timeStamp = 0;
    }
    
    void postTweet(int userId, int tweetId) {
        // Initialize followees set if not existing
        if (!follows.count(userId))
            follows[userId].insert(userId);
        tweets[userId].push_back({timeStamp++, tweetId});
    }
    
    vector<int> getNewsFeed(int userId) {
        vector<int> result;
        
        // Max-heap: (time, tweetId)
        priority_queue<pair<int,int>> pq;
        
        // Make sure user follows themselves
        if (!follows.count(userId))
            follows[userId].insert(userId);
        
        // Collect recent tweets
        for (auto &f : follows[userId]) {
            if (tweets.count(f)) {
                for (auto &t : tweets[f]) {
                    pq.push({t.first, t.second});
                }
            }
        }
        
        // Take top 10
        while (!pq.empty() && (int)result.size() < 10) {
            result.push_back(pq.top().second);
            pq.pop();
        }
        
        return result;
    }
    
    void follow(int followerId, int followeeId) {
        if (!follows.count(followerId))
            follows[followerId].insert(followerId);
        follows[followerId].insert(followeeId);
    }
    
    void unfollow(int followerId, int followeeId) {
        // Cannot unfollow self
        if (followerId == followeeId) return;
        if (follows.count(followerId))
            follows[followerId].erase(followeeId);
    }
};
