#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

// Trie Node for Aho-Corasick Automaton
struct Node {
    int next[10];
    int fail;
    int match_count; // Number of powers of 2 ending at this state

    Node() {
        fill(next, next + 10, -1);
        fail = 0;
        match_count = 0;
    }
};

vector<Node> trie;

// BigInt multiplication by 2 using strings
string multiply_by_2(const string& s) {
    string res = "";
    int carry = 0;
    for (int i = s.length() - 1; i >= 0; --i) {
        int val = (s[i] - '0') * 2 + carry;
        res += (val % 10) + '0';
        carry = val / 10;
    }
    if (carry > 0) res += carry + '0';
    reverse(res.begin(), res.end());
    return res;
}

// Insert a power of 2 into the Trie
void insert_string(const string& s) {
    int u = 0;
    for (char c : s) {
        int d = c - '0';
        if (trie[u].next[d] == -1) {
            trie[u].next[d] = trie.size();
            trie.emplace_back();
        }
        u = trie[u].next[d];
    }
    trie[u].match_count++;
}

// Build Failure Links for Aho-Corasick
void build_aho_corasick() {
    queue<int> q;
    
    // Initialize root's children
    for (int i = 0; i < 10; ++i) {
        if (trie[0].next[i] != -1) {
            trie[trie[0].next[i]].fail = 0;
            q.push(trie[0].next[i]);
        } else {
            trie[0].next[i] = 0; // Missing paths from root go back to root
        }
    }
    
    // BFS to build failure links
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        
        // Accumulate matches from the failure link
        // If a state's fail link ends a valid word, the current state also contains it!
        trie[u].match_count += trie[trie[u].fail].match_count;
        
        for (int i = 0; i < 10; ++i) {
            if (trie[u].next[i] != -1) {
                trie[trie[u].next[i]].fail = trie[trie[u].fail].next[i];
                q.push(trie[u].next[i]);
            } else {
                // Path compression: shortcut to the fail link's transition
                trie[u].next[i] = trie[trie[u].fail].next[i];
            }
        }
    }
}

// Global initialization to avoid TLE across multiple test cases
void precompute() {
    trie.emplace_back(); // Root node at index 0
    
    string current_pow = "1";
    insert_string(current_pow);
    
    // Precompute 2^1 to 2^800
    for (int i = 1; i <= 800; ++i) {
        current_pow = multiply_by_2(current_pow);
        insert_string(current_pow);
    }
    
    build_aho_corasick();
}

void solve() {
    string s;
    cin >> s;
    
    long long total_powers = 0;
    int u = 0;
    
    // Traverse the string in pure O(N) using the automaton
    for (char c : s) {
        int d = c - '0';
        u = trie[u].next[d];
        total_powers += trie[u].match_count;
    }
    
    cout << total_powers << "\n";
}

int main() {
    // Esport-level Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    precompute();
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    
    return 0;
}
