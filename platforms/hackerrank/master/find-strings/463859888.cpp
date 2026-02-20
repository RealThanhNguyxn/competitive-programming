#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Suffix Array construction in O(N log N) time using prefix doubling
vector<int> build_SA(const string& s) {
    int n = s.length();
    vector<int> p(n), c(n), cnt(max(256, n), 0);
    
    for (int i = 0; i < n; i++) cnt[(unsigned char)s[i]]++;
    for (int i = 1; i < 256; i++) cnt[i] += cnt[i - 1];
    for (int i = 0; i < n; i++) p[--cnt[(unsigned char)s[i]]] = i;
    
    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; i++) {
        if (s[p[i]] != s[p[i - 1]]) classes++;
        c[p[i]] = classes - 1;
    }
    
    vector<int> pn(n), cn(n);
    for (int h = 0; (1 << h) < n; ++h) {
        for (int i = 0; i < n; i++) {
            pn[i] = p[i] - (1 << h);
            if (pn[i] < 0) pn[i] += n;
        }
        fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < n; i++) cnt[c[pn[i]]]++;
        for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) p[--cnt[c[pn[i]]]] = pn[i];
        
        cn[p[0]] = 0;
        classes = 1;
        for (int i = 1; i < n; i++) {
            pair<int, int> cur = {c[p[i]], c[(p[i] + (1 << h)) % n]};
            pair<int, int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << h)) % n]};
            if (cur != prev) classes++;
            cn[p[i]] = classes - 1;
        }
        c.swap(cn);
    }
    return p;
}

// LCP array construction using Kasai's algorithm in O(N) time
vector<int> build_LCP(const string& s, const vector<int>& p) {
    int n = s.length();
    vector<int> rank(n);
    for (int i = 0; i < n; i++) rank[p[i]] = i;
    
    int k = 0;
    vector<int> lcp(n - 1, 0);
    for (int i = 0; i < n; i++) {
        if (rank[i] == n - 1) {
            k = 0;
            continue;
        }
        int j = p[rank[i] + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
        lcp[rank[i]] = k;
        if (k) k--;
    }
    return lcp;
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    if (!(cin >> n)) return 0;
    
    vector<string> w(n);
    string s = "";
    for (int i = 0; i < n; i++) {
        cin >> w[i];
        s += w[i];
        s += (char)(i + 1); // Insert a unique delimiter character bounded < 'a'
    }
    s += (char)(0); // Terminal character definitively smaller than everything else
    
    int L = s.length();
    
    // valid_len will store the distance of suffix string relative to its nearest delimiter boundary
    vector<int> valid_len(L, 0);
    int current_len = 0;
    for(int i = L - 1; i >= 0; i--) {
        if((unsigned char)s[i] <= n) current_len = 0;
        else current_len++;
        valid_len[i] = current_len;
    }
    
    // Construct suffix sorting & prefix alignments
    vector<int> p = build_SA(s);
    vector<int> lcp = build_LCP(s, p);
    
    vector<long long> prefix_sums;
    vector<int> valid_p;
    vector<int> valid_lcp;

    long long current_total = 0;

    for(int i = 0; i < L; i++) {
        int idx = p[i];
        // Skip over all trailing delimiters at string bounds
        if ((unsigned char)s[idx] <= n) continue; 
        
        int v_len = valid_len[idx];
        int lcp_val = 0;
        
        if (!valid_p.empty()) {
            lcp_val = lcp[i - 1]; // Pulls the shared pattern size intersecting adjacent suffixes
        }
        
        long long new_subs = v_len - lcp_val;
        if (new_subs > 0) {
            current_total += new_subs;
            prefix_sums.push_back(current_total);
            valid_p.push_back(idx);
            valid_lcp.push_back(lcp_val);
        }
    }
    
    int q;
    if (!(cin >> q)) return 0;
    
    // Answer the queries rapidly
    for (int i = 0; i < q; i++) {
        long long k;
        cin >> k;
        if (k > current_total) {
            cout << "INVALID\n";
        } else {
            // Find appropriate contiguous bucket where the requested substring resides
            auto it = lower_bound(prefix_sums.begin(), prefix_sums.end(), k);
            int idx = distance(prefix_sums.begin(), it);
            long long prev_sum = (idx == 0) ? 0 : prefix_sums[idx - 1];
            long long diff = k - prev_sum;
            
            int length = valid_lcp[idx] + diff;
            cout << s.substr(valid_p[idx], length) << "\n";
        }
    }
    return 0;
}
