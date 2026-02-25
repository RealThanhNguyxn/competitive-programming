class Solution {
public:
    string sortString(string s) {
        map<char, int> freq{};
        for(char ch : s)
            freq[ch]++;
        string ans{};
        int mx = 0;
        for(auto p : freq)
            mx = max(mx, p.second);

         map<char, int>::iterator it = freq.begin();
        while(mx > 0)
        {
            while(it != freq.end())
            {
                if(it->second > 0)
                {
                    ans += it->first;
                    --(it->second);
                }
                ++it;
            }
            --mx;
            if(mx > 0)
            {
                while(it != freq.begin())
                {
                    --it;
                    if(it->second > 0)
                    {
                        ans += it->first;
                        --(it->second);
                    }
                }
                --mx;
            }
        }
        return ans;
    }
};
