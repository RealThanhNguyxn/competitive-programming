struct Trie {
    Trie* child[2];
    int cnt = 0;
    Trie() { child[0] = child[1] = nullptr; }
};
class Solution {
private:
    Trie* root = new Trie();
    void insert(int num) {
        Trie* p = root;
        for (int b = 14; b >= 0; --b) {
            int bit = (num >> b) & 1;
            if (!p->child[bit]) p->child[bit] = new Trie();
            p = p->child[bit];
            ++p->cnt;
        }
    }
    int count(int num, int limit) {
        Trie* p = root;
        int res = 0;
        for (int b = 14; b >= 0; --b) {
            if (!p) break;
            int nbit = (num >> b) & 1;
            int lbit = (limit >> b) & 1;
            if (lbit == 1) {
                if (p->child[nbit]) res += p->child[nbit]->cnt;
                p = p->child[nbit ^ 1];
            } 
            else p = p->child[nbit];
        }
        return res;
    }
public:
    int countPairs(vector<int>& nums, int low, int high) {
        int res = 0;
        for (int i = 0, n = nums.size(); i < n; ++i) {
            int num = nums[i];
            res += count(num , high + 1) - count(num , low);
            insert(num);
        }
        return res;
    }
};
