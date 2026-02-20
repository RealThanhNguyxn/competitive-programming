#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <algorithm>

using namespace std;

struct State {
    int len, link;
    int next[26];
    long long cnt;
};

const int MAXLEN = 200005; // Maximum possible states is 2*N
State st[MAXLEN];
int sz_sam, last;

// Initialize the Suffix Automaton
void sam_init() {
    st[0].len = 0;
    st[0].link = -1;
    st[0].cnt = 0;
    memset(st[0].next, -1, sizeof(st[0].next));
    sz_sam = 1;
    last = 0;
}

// Extend SAM with the next character
void sam_extend(char c) {
    int cur = sz_sam++;
    st[cur].len = st[last].len + 1;
    st[cur].cnt = 1; // Mark as an original prefix
    memset(st[cur].next, -1, sizeof(st[cur].next));
    
    int p = last;
    int c_idx = c - 'a';
    while (p != -1 && st[p].next[c_idx] == -1) {
        st[p].next[c_idx] = cur;
        p = st[p].link;
    }
    
    if (p == -1) {
        st[cur].link = 0;
    } else {
        int q = st[p].next[c_idx];
        if (st[p].len + 1 == st[q].len) {
            st[cur].link = q;
        } else {
            // Clone state
            int clone = sz_sam++;
            st[clone].len = st[p].len + 1;
            memcpy(st[clone].next, st[q].next, sizeof(st[q].next));
            st[clone].link = st[q].link;
            st[clone].cnt = 0; // Cloned states are not original prefixes
            
            while (p != -1 && st[p].next[c_idx] == q) {
                st[p].next[c_idx] = clone;
                p = st[p].link;
            }
            st[q].link = st[cur].link = clone;
        }
    }
    last = cur;
}

int c[MAXLEN];
int order[MAXLEN];

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    string s;
    if (cin >> s) {
        sam_init();
        for (char ch : s) {
            sam_extend(ch);
        }
        
        int n = s.length();
        
        // Radix sort states by length in O(N) to process them bottom-up
        for (int i = 0; i < sz_sam; i++) c[i] = 0;
        for (int i = 0; i < sz_sam; i++) c[st[i].len]++;
        for (int i = 1; i <= n; i++) c[i] += c[i - 1];
        for (int i = 0; i < sz_sam; i++) order[--c[st[i].len]] = i;
        
        long long max_value = 0;
        
        // Propagate the occurrence counts down the suffix links
        for (int i = sz_sam - 1; i > 0; i--) {
            int p = order[i];
            max_value = max(max_value, (long long)st[p].len * st[p].cnt);
            if (st[p].link != -1) {
                st[st[p].link].cnt += st[p].cnt;
            }
        }
        
        cout << max_value << "\n";
    }
    return 0;
}
