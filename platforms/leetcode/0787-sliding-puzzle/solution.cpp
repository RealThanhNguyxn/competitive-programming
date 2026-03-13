class Solution {
public:
    vector<pair<int, int>> dirs = {{0,-1},{-1,0},{0,1},{1,0}};
    bool isSolvable(vector<vector<int>>& board)
    {
        vector<int> flatten(5);
        int idx = 0;
        for(int i = 0; i < 2; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                if(board[i][j] != 0){
                    flatten[idx] = board[i][j];
                    idx++;
                }
            }
        }
        int inversions = 0;
        for(int i = 0; i < 5; i++)
        {
            for(int j = i + 1; j < 5; j++)
            {
                if(flatten[i] > flatten[j]) inversions++;
            }
        }

        if((inversions & 1) == 1) return false;
        return true;
    }

    pair<int, int> findBlank(const vector<vector<int>>& state)
    {
        for(int i = 0; i < 2; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                if(state[i][j] == 0) return {i, j};
            }
        }
        return {-1,-1};
    }

    int bfs(vector<vector<int>> state, set<vector<vector<int>>>& s, auto goal)
    {
        if(state == goal) return 0;
        queue<pair<vector<vector<int>>, int>> q;
        q.push({state, 0});
        s.insert(state);
        while(!q.empty())
        {
            auto [front, dist] = q.front();
            if(front == goal) return dist;
            auto [x,y] = findBlank(front);
            q.pop();
            for(auto [dx, dy]: dirs)
            {
                if(dx + x < 0 || dx + x >= 2 || dy + y < 0 || dy + y >= 3) continue;
                auto newstate = front;
                swap(newstate[dx + x][dy + y], newstate[x][y]);
                if(s.find(newstate) != s.end()) continue;
                s.insert(newstate);
                q.push({newstate, dist + 1});
            }
        }
        return -1;
    }

    int slidingPuzzle(vector<vector<int>>& board) {        
        if(!isSolvable(board)) return -1;
        vector<vector<int>> goal = {{1,2,3},{4,5,0}};
        set<vector<vector<int>>> s = {};
        return bfs(board, s, goal);
    }
};
