#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int inf = 1000000000;

const int kN = 200000 + 5;
const int kS = kN * 12;

int n, m, L;
ll K;
int a[kN], b[kN], c[kN], d[kN];
int va[kN], vb[kN], vc[kN], vd[kN];
int na[kN], rk[kN], ord_[kN];
priority_queue<int> q_[kN];

struct Info {
  int mn, id;
  Info() : mn(0), id(-1) {}
  Info(int _mn, int _id) : mn(_mn), id(_id) {}
};

Info operator+(Info x, Info y) {
  return Info(
      min(x.mn, y.mn),
      max((x.mn <= y.mn) ? x.id : -inf, (x.mn >= y.mn) ? y.id : -inf)
  );
}

#define ls (o << 1)
#define rs (o << 1 | 1)

struct SGT {
  Info info[kS];
  int tag[kS];

  void Up(int o) { info[o] = info[ls] + info[rs]; }
  void Adt(int o, int t) { info[o].mn += t, tag[o] += t; }

  void Dn(int o) {
    if (int &t = tag[o]) {
      Adt(ls, t), Adt(rs, t), t = 0;
    }
  }

  void Init(int o, int l, int r) {
    tag[o] = 0;
    if (l == r) return void(info[o] = Info(-1 - l, l));
    int mid = (l + r) >> 1;
    Init(ls, l, mid);
    Init(rs, mid + 1, r);
    Up(o);
  }

  void Update(int o, int l, int r, int x, int y, int v) {
    if ((l > y) || (r < x)) return;
    if ((l >= x) && (r <= y)) return Adt(o, v);
    Dn(o);
    int mid = (l + r) >> 1;
    Update(ls, l, mid, x, y, v);
    Update(rs, mid + 1, r, x, y, v);
    Up(o);
  }

  Info Query(int o, int l, int r, int x, int y) {
    if ((l > y) || (r < x)) return Info(0, -1);
    if ((l >= x) && (r <= y)) return info[o];
    Dn(o);
    int mid = (l + r) >> 1;
    return Query(ls, l, mid, x, y) + Query(rs, mid + 1, r, x, y);
  }

  int Find(int o, int l, int r, int x, int v) {
    if (info[o].mn > v) return r + 1;
    if (l == r) return r;
    Dn(o);
    int mid = (l + r) >> 1;
    if (mid < x) return Find(rs, mid + 1, r, x, v);
    int lft = Find(ls, l, mid, x, v);
    return (lft > mid) ? Find(rs, mid + 1, r, x, v) : lft;
  }
} sgt;

void Work(int n, int m, int *a, int *b, int *c, int *d, ll K) {
  L = n + n + n;
  sgt.Init(1, 0, L);
  fill_n(q_, n, priority_queue<int>());

  for (int i = 0; i < n; i++) {
    int p = (ll)i * m % n;
    na[i] = a[p];
    rk[p] = i;
    ord_[i] = p;
  }

  vector<pair<int, int>> vec;
  vec.reserve(n + m);
  for (int i = 0; i < n; i++) vec.emplace_back(a[i], i);
  for (int i = 0; i < m; i++) vec.emplace_back(b[i], i + n);
  sort(vec.begin(), vec.end());

  auto Update = [&](int p, int v) {
    sgt.Update(1, 0, L, p, L, v);
    sgt.Update(1, 0, L, p + n, L, v);
    sgt.Update(1, 0, L, p + n + n, L, v);
  };

  auto AddToken = [&](int p, int tok) -> int {
    q_[p].push(tok);
    Update(p, 1), p += n;

    Info info = sgt.Query(1, 0, L, 0, p - 1);
    int l = info.id + 1;
    int r = sgt.Find(1, 0, L, l, info.mn);
    int top = q_[l % n].top();

    if ((r <= L) && ((top == -inf) || (top + (ll)(r - l) * m < K))) {
      return -1 - r;
    }

    q_[l % n].pop();
    Update(l % n, -1);
    return top;
  };

  for (auto k : vec) {
    int val, id, sq = 0;
    tie(val, id) = k;
    if (id >= n) id -= n, sq = 1;

    int p, tok;
    if (!sq) {
      p = rk[id], tok = -inf;
    } else {
      p = rk[id % n], tok = id;
    }

    int v = AddToken(p, tok);
    if (v >= 0) d[v] = val;
    else c[ord_[(-1 - v) % n]] = val;
  }
}

void Solve() {
  cin >> n >> m >> K;
  for (int i = 0; i < n; i++) cin >> a[i];
  for (int i = 0; i < m; i++) cin >> b[i];

  int g = gcd(n, m);
  for (int r = 0; r < g; r++) {
    int cn = 0, cm = 0;
    for (int i = r; i < n; i += g) va[cn++] = a[i];
    for (int i = r; i < m; i += g) vb[cm++] = b[i];

    ll Kr = K / g + (K % g > r);
    Work(cn, cm, va, vb, vc, vd, Kr);

    for (int i = 0, j = r; i < cn; i++, j += g) c[j] = vc[i];
    for (int i = 0, j = r; i < cm; i++, j += g) d[j] = vd[i];
  }

  for (int i = 0; i < n; i++) cout << c[i] << " \n"[i == n - 1];
  for (int i = 0; i < m; i++) cout << d[i] << " \n"[i == m - 1];
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--) Solve();
  return 0;
}
