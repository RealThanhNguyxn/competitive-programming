#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

struct Eertree {
    struct Node {
        int len;                    // palindrome length
        int link;                   // suffix link
        array<int, 8> next;         // transitions for 'a'..'h'
        long long occ;              // occurrence count
        Node(int l = 0) : len(l), link(0), occ(0) {
            next.fill(0);
        }
    };

    vector<Node> t;
    string s;
    int last; // node of longest suffix palindrome of current prefix

    Eertree(int n = 0) {
        t.reserve(n + 3);

        // Node 0: len = -1 (imaginary root)
        // Node 1: len = 0  (empty string root)
        t.push_back(Node(-1));
        t.push_back(Node(0));
        t[0].link = 0;
        t[1].link = 0;
        last = 1;
    }

    int get_link(int v, int pos) {
        while (true) {
            int curLen = t[v].len;
            int leftPos = pos - 1 - curLen;
            if (leftPos >= 0 && s[leftPos] == s[pos]) return v;
            v = t[v].link;
        }
    }

    void add_char(char ch) {
        s.push_back(ch);
        int pos = (int)s.size() - 1;
        int c = ch - 'a';

        int cur = get_link(last, pos);

        if (t[cur].next[c] == 0) {
            int newNode = (int)t.size();
            t.push_back(Node(t[cur].len + 2));

            if (t[newNode].len == 1) {
                t[newNode].link = 1; // single char -> empty root
            } else {
                int linkCand = get_link(t[cur].link, pos);
                t[newNode].link = t[linkCand].next[c];
            }

            t[cur].next[c] = newNode;
        }

        last = t[cur].next[c];
        t[last].occ++;
    }

    long long solve() {
        // Propagate occurrences from longer palindromes to suffix palindromes.
        // Reverse creation order works because suffix links always point to older nodes.
        for (int v = (int)t.size() - 1; v >= 2; --v) {
            t[t[v].link].occ += t[v].occ;
        }

        long long ans = 0;
        for (int v = 2; v < (int)t.size(); ++v) {
            long long c = t[v].occ;
            long long add = (c * (c - 1) / 2) % MOD;
            ans += add;
            if (ans >= MOD) ans -= MOD;
        }
        return ans % MOD;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    Eertree et((int)s.size());
    for (char ch : s) et.add_char(ch);

    cout << et.solve() << '\n';
    return 0;
}
