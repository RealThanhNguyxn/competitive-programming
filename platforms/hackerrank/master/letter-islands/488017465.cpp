#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'letterIslands' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING s
 *  2. INTEGER k
 */

long long letterIslands(string s, int k) {
    int n = (int)s.size();
    if (n == 0) {
        return 0;
    }
    struct GapNode {
        int key;
        int pr;
        int cnt;
        int sz;
        GapNode* l;
        GapNode* r;
        GapNode(int k, int p) : key(k), pr(p), cnt(1), sz(1), l(nullptr), r(nullptr) {
        }
    };
    struct GapTreap {
        GapNode* root;
        unsigned long long rngState;
        GapTreap() : root(nullptr), rngState(88172645463325252ULL) {
        }
        int nextPr() {
            rngState += 0x9e3779b97f4a7c15ULL;
            unsigned long long z = rngState;
            z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
            z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
            z = z ^ (z >> 31);
            return (int)(z >> 33);
        }
        int getSize(GapNode* t) {
            return t ? t->sz : 0;
        }
        void upd(GapNode* t) {
            if (t) {
                t->sz = t->cnt + getSize(t->l) + getSize(t->r);
            }
        }
        void split(GapNode* t, int key, GapNode* &l, GapNode* &r) {
            if (!t) {
                l = nullptr;
                r = nullptr;
                return;
            }
            if (t->key < key) {
                split(t->r, key, t->r, r);
                l = t;
                upd(l);
            } else {
                split(t->l, key, l, t->l);
                r = t;
                upd(r);
            }
        }
        GapNode* mergeTreap(GapNode* a, GapNode* b) {
            if (!a) {
                return b;
            }
            if (!b) {
                return a;
            }
            if (a->pr > b->pr) {
                a->r = mergeTreap(a->r, b);
                upd(a);
                return a;
            }
            b->l = mergeTreap(a, b->l);
            upd(b);
            return b;
        }
        void deleteTreap(GapNode* t) {
            if (!t) {
                return;
            }
            deleteTreap(t->l);
            deleteTreap(t->r);
            delete t;
        }
        void insertGap(int key) {
            GapNode* l;
            GapNode* midR;
            split(root, key, l, midR);
            GapNode* mid;
            GapNode* r;
            split(midR, key + 1, mid, r);
            if (mid) {
                mid->cnt++;
                upd(mid);
                root = mergeTreap(l, mergeTreap(mid, r));
            } else {
                GapNode* nd = new GapNode(key, nextPr());
                root = mergeTreap(l, mergeTreap(nd, r));
            }
        }
        void eraseGap(int key) {
            GapNode* l;
            GapNode* midR;
            split(root, key, l, midR);
            GapNode* mid;
            GapNode* r;
            split(midR, key + 1, mid, r);
            if (mid) {
                if (mid->cnt > 1) {
                    mid->cnt--;
                    upd(mid);
                    root = mergeTreap(l, mergeTreap(mid, r));
                } else {
                    deleteTreap(mid);
                    root = mergeTreap(l, r);
                }
            } else {
                root = mergeTreap(l, r);
            }
        }
        int kth(int k) {
            GapNode* t = root;
            while (t) {
                int leftSize = getSize(t->l);
                if (k <= leftSize) {
                    t = t->l;
                } else if (k <= leftSize + t->cnt) {
                    return t->key;
                } else {
                    k -= leftSize + t->cnt;
                    t = t->r;
                }
            }
            return -1;
        }
        void clear() {
            deleteTreap(root);
            root = nullptr;
        }
    };
    struct State {
        int next[26];
        int link;
        int len;
        State() : link(-1), len(0) {
            memset(next, -1, sizeof(next));
        }
    };
    vector<State> st;
    st.reserve(2 * n + 5);
    st.push_back(State());
    st[0].link = -1;
    st[0].len = 0;
    vector<int> statePos;
    statePos.push_back(-1);
    int last = 0;
    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        int cur = (int)st.size();
        st.push_back(State());
        statePos.push_back(i);
        st[cur].len = st[last].len + 1;
        int p = last;
        while (p != -1 && st[p].next[c] == -1) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = (int)st.size();
                State cloneState = st[q];
                cloneState.len = st[p].len + 1;
                st.push_back(cloneState);
                statePos.push_back(-1);
                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = clone;
                st[cur].link = clone;
            }
        }
        last = cur;
    }
    int sz = (int)st.size();
    vector<vector<int> > children(sz);
    for (int i = 1; i < sz; i++) {
        children[st[i].link].push_back(i);
    }
    vector<int> order;
    order.reserve(sz);
    vector<int> stack;
    stack.push_back(0);
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        order.push_back(u);
        for (int v : children[u]) {
            stack.push_back(v);
        }
    }
    struct DsuSet {
        set<int>* pos;
        GapTreap* gaps;
    };
    vector<DsuSet*> dsu(sz, nullptr);
    auto insertPos = [](DsuSet* ds, int p) {
        set<int>* S = ds->pos;
        auto it = S->lower_bound(p);
        int succ = -1;
        int pred = -1;
        if (it != S->end()) {
            succ = *it;
        }
        if (it != S->begin()) {
            auto it2 = it;
            --it2;
            pred = *it2;
        }
        if (pred != -1 && succ != -1) {
            ds->gaps->eraseGap(succ - pred);
        }
        if (pred != -1) {
            ds->gaps->insertGap(p - pred);
        }
        if (succ != -1) {
            ds->gaps->insertGap(succ - p);
        }
        S->insert(p);
    };
    long long ans = 0;
    for (int oi = sz - 1; oi >= 0; oi--) {
        int u = order[oi];
        DsuSet* base = nullptr;
        size_t bestSize = 0;
        for (int v : children[u]) {
            if (dsu[v] && dsu[v]->pos->size() > bestSize) {
                bestSize = dsu[v]->pos->size();
                base = dsu[v];
            }
        }
        if (!base) {
            base = new DsuSet();
            base->pos = new set<int>();
            base->gaps = new GapTreap();
        }
        for (int v : children[u]) {
            DsuSet* child = dsu[v];
            if (!child || child == base) {
                continue;
            }
            for (int p : *(child->pos)) {
                insertPos(base, p);
            }
            child->gaps->clear();
            delete child->gaps;
            delete child->pos;
            delete child;
            dsu[v] = nullptr;
        }
        if (statePos[u] >= 0) {
            insertPos(base, statePos[u]);
        }
        dsu[u] = base;
        if (u != 0) {
            int low = st[st[u].link].len;
            int high = st[u].len;
            long long cntLen = (long long)high - low;
            if (cntLen > 0) {
                long long m = (long long)base->pos->size();
                if ((long long)k <= m) {
                    if (m == 1) {
                        if (k == 1) {
                            ans += cntLen;
                        }
                    } else {
                        long long r = m - k;
                        long long Lbound = 0;
                        long long Rbound = -1;
                        if (r == 0) {
                            int g1 = base->gaps->kth(1);
                            Lbound = (long long)low + 1;
                            Rbound = min((long long)high, (long long)g1 - 1);
                        } else if (r == m - 1) {
                            int gmax = base->gaps->kth((int)(m - 1));
                            Lbound = max((long long)low + 1, (long long)gmax);
                            Rbound = high;
                        } else {
                            int a = base->gaps->kth((int)r);
                            int b = base->gaps->kth((int)r + 1);
                            Lbound = max((long long)low + 1, (long long)a);
                            Rbound = min((long long)high, (long long)b - 1);
                        }
                        if (Rbound >= Lbound) {
                            ans += Rbound - Lbound + 1;
                        }
                    }
                }
            }
        }
    }
    return ans;
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    string k_temp;
    getline(cin, k_temp);

    int k = stoi(ltrim(rtrim(k_temp)));

    long long result = letterIslands(s, k);
    fout << result << "\n";

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}
