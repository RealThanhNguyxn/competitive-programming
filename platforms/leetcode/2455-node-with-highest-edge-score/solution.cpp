class Solution {
public:
    int edgeScore(vector<int>& edges) {
        
        int n = edges.size();
        vector<long long> indegree_score(n,0);

        for(int i = 0; i < n; i++){
            indegree_score[edges[i]] += i;
        }

        long long maxi = *max_element(indegree_score.begin(), indegree_score.end());
        int ind = n;

        for(int i = 0 ; i < n ; i++){
            if(indegree_score[i] == maxi){
                ind = min(ind,i);
            }
        }

        return ind;
    }
};
