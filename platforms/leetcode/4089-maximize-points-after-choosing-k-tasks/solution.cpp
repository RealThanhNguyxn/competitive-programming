class Solution {
public:
    long long maxPoints(vector<int>& technique1, vector<int>& technique2, int k) {
        

        priority_queue<int> pq;
        long long ans = 0;
        int n = technique1.size();
        for(int i=0;i<n;i++)
        {
            ans += 1LL*technique2[i];

            pq.push(technique1[i]-technique2[i]);
        }

        while(k--)
        {
            ans += pq.top();
            pq.pop();
        }

        while(!pq.empty() && pq.top()>0)
        {
            ans += pq.top();
            pq.pop();
        }
        return ans;
    }
};
