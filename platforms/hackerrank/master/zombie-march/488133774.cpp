#include <bits/stdc++.h>
using namespace std;
using ld = long double;

// ---------- tiny spin thread pool ----------
struct Pool {
    int P = 1;
    vector<thread> workers;
    atomic<int> gen{0};
    atomic<int> doneCnt{0};
    atomic<bool> stopFlag{false};
    function<void(int)> job;

    Pool() = default;
    explicit Pool(int p) { init(p); }
    void init(int p) {
        P = max(1, p);
        if (P == 1) return;
        try {
            for (int tid = 1; tid < P; tid++) {
                workers.emplace_back([this, tid]() {
                    int seen = 0;
                    int spins = 0;
                    while (!stopFlag.load(memory_order_acquire)) {
                        int g = gen.load(memory_order_acquire);
                        if (g != seen) {
                            seen = g;
                            spins = 0;
                            if (stopFlag.load(memory_order_acquire)) break;
                            job(tid);
                            doneCnt.fetch_add(1, memory_order_release);
                        } else {
                            if (++spins < 2000) {
#if defined(__x86_64__) || defined(__i386__)
                                __builtin_ia32_pause();
#endif
                            } else {
                                this_thread::yield();
                                spins = 0;
                            }
                        }
                    }
                });
            }
        } catch (...) {
            stopFlag.store(true, memory_order_release);
            gen.fetch_add(1, memory_order_release);
            for (auto& t : workers) if (t.joinable()) t.join();
            workers.clear();
            P = 1;
        }
    }
    void run(const function<void(int)>& f) {
        if (P == 1) { f(0); return; }
        job = f;
        doneCnt.store(0, memory_order_release);
        gen.fetch_add(1, memory_order_release);
        f(0);
        int spins = 0;
        while (doneCnt.load(memory_order_acquire) < P - 1) {
            if (++spins < 2000) {
#if defined(__x86_64__) || defined(__i386__)
                __builtin_ia32_pause();
#endif
            } else {
                this_thread::yield();
                spins = 0;
            }
        }
    }
    ~Pool() {
        if (!workers.empty()) {
            stopFlag.store(true, memory_order_release);
            gen.fetch_add(1, memory_order_release);
            for (auto& t : workers) if (t.joinable()) t.join();
        }
    }
};


struct Solver {
    int n = 0;
    long long K = 0;
    vector<int> off;      // CSR offsets, size n+1
    vector<int> adj;      // CSR neighbors
    vector<int> deg;
    vector<double> invSqrtDeg;
    vector<double> sqrtDeg;
    int maxDeg = 0;
    Pool pool;
    vector<pair<int,int>> chunks; // node ranges per thread
    vector<int> permOrder; // permOrder[newIdx] = oldIdx
    atomic<int> barCount{0};
    atomic<int> barGen{0};
    void barrier() {
        int g = barGen.load(memory_order_acquire);
        if (barCount.fetch_add(1, memory_order_acq_rel) == pool.P - 1) {
            barCount.store(0, memory_order_release);
            barGen.store(g + 1, memory_order_release);
        } else {
            int spins = 0;
            while (barGen.load(memory_order_acquire) == g) {
                if (++spins < 5000) {
#if defined(__x86_64__) || defined(__i386__)
                    __builtin_ia32_pause();
#endif
                } else {
                    this_thread::yield();
                    spins = 0;
                }
            }
        }
    }

    Solver(int n_, long long K_, const vector<pair<int,int>>& edges, int nthreads) : n(n_), K(K_) {
        vector<vector<int>> tmp0(n);
        vector<pair<int,int>> es = edges;
        sort(es.begin(), es.end());
        es.erase(unique(es.begin(), es.end()), es.end());
        for (auto& e : es) {
            int u = e.first, v = e.second;
            if (u == v) continue;
            tmp0[u].push_back(v);
            tmp0[v].push_back(u);
        }
        for (int i = 0; i < n; i++) {
            sort(tmp0[i].begin(), tmp0[i].end());
            tmp0[i].erase(unique(tmp0[i].begin(), tmp0[i].end()), tmp0[i].end());
        }
        // Reverse Cuthill-McKee ordering for cache locality in matvec gathers
        vector<int> perm(n, -1);
        vector<int> order;
        order.reserve(n);
        vector<int> bfsq;
        vector<char> seen(n, 0);
        vector<int> nodesByDeg(n);
        iota(nodesByDeg.begin(), nodesByDeg.end(), 0);
        sort(nodesByDeg.begin(), nodesByDeg.end(), [&](int x, int y) { return tmp0[x].size() < tmp0[y].size(); });
        for (int s0 : nodesByDeg) {
            if (seen[s0]) continue;
            vector<int> compOrder;
            bfsq.clear();
            bfsq.push_back(s0);
            seen[s0] = 1;
            size_t head = 0;
            while (head < bfsq.size()) {
                int u = bfsq[head++];
                compOrder.push_back(u);
                vector<int> nbrs;
                for (int to : tmp0[u]) if (!seen[to]) nbrs.push_back(to);
                sort(nbrs.begin(), nbrs.end(), [&](int x, int y) { return tmp0[x].size() < tmp0[y].size(); });
                for (int to : nbrs) {
                    if (!seen[to]) { seen[to] = 1; bfsq.push_back(to); }
                }
            }
            reverse(compOrder.begin(), compOrder.end());
            for (int u : compOrder) order.push_back(u);
        }
        for (int i = 0; i < n; i++) perm[order[i]] = i;
        permOrder = order;
        vector<vector<int>> tmp(n);
        for (int u = 0; u < n; u++) {
            for (int to : tmp0[u]) tmp[perm[u]].push_back(perm[to]);
        }
        off.assign(n + 1, 0);
        deg.assign(n, 0);
        for (int i = 0; i < n; i++) {
            sort(tmp[i].begin(), tmp[i].end());
            tmp[i].erase(unique(tmp[i].begin(), tmp[i].end()), tmp[i].end());
            deg[i] = (int)tmp[i].size();
            maxDeg = max(maxDeg, deg[i]);
            off[i + 1] = off[i] + deg[i];
        }
        adj.resize(off[n]);
        for (int i = 0; i < n; i++) copy(tmp[i].begin(), tmp[i].end(), adj.begin() + off[i]);
        invSqrtDeg.assign(n, 0.0);
        sqrtDeg.assign(n, 0.0);
        for (int i = 0; i < n; i++) if (deg[i] > 0) {
            sqrtDeg[i] = sqrt((double)deg[i]);
            invSqrtDeg[i] = 1.0 / sqrtDeg[i];
        }
        pool.init(nthreads);
        // chunks balanced by edge count
        int P = pool.P;
        chunks.clear();
        long long totalE = off[n];
        long long target = max(1LL, totalE / P);
        int start = 0;
        long long acc = 0;
        for (int i = 0; i < n; i++) {
            acc += deg[i];
            if ((int)chunks.size() < P - 1 && acc >= target) {
                chunks.push_back({start, i + 1});
                start = i + 1;
                acc = 0;
            }
        }
        chunks.push_back({start, n});
        while ((int)chunks.size() < P) chunks.push_back({n, n});
    }

    // y = S x, S = D^{-1/2} A D^{-1/2}; isolated nodes: y_i = 0
    void matvecS(const vector<double>& x, vector<double>& y, vector<double>& w) {
        pool.run([&](int tid) {
            int lo = chunks[tid].first;
            int hi = chunks[tid].second;
            for (int i = lo; i < hi; i++) w[i] = x[i] * invSqrtDeg[i];
        });
        pool.run([&](int tid) {
            int lo = chunks[tid].first;
            int hi = chunks[tid].second;
            for (int i = lo; i < hi; i++) {
                double s = 0.0;
                for (int e = off[i]; e < off[i + 1]; e++) s += w[adj[e]];
                y[i] = s * invSqrtDeg[i];
            }
        });
    }

    ld dot(const vector<double>& a, const vector<double>& b) {
        vector<ld> partial(pool.P, 0.0L);
        pool.run([&](int tid) {
            int lo = chunks[tid].first;
            int hi = chunks[tid].second;
            ld s = 0.0L;
            for (int i = lo; i < hi; i++) s += (ld)a[i] * (ld)b[i];
            partial[tid] = s;
        });
        ld s = 0.0L;
        for (ld v : partial) s += v;
        return s;
    }

    // Chebyshev coefficients c_j for z^K on [-1,1], j=0..dcheb (only parity of K nonzero)
    vector<double> chebCoeffs(int& dcheb, ld bnorm) {
        long long k = K;
        vector<ld> r;
        r.reserve(30000);
        int start = (int)(k % 2);
        r.assign(30000, 0.0L);
        r[start] = 1.0L;
        ld sum = (start == 0 ? 0.5L : 1.0L) * r[start];
        int j = start;
        ld sqrtk = sqrt((ld)max<long long>(k, 1));
        while (true) {
            if (j + 2 > k) break;
            ld nxt = r[j] * (ld)(k - j) / (ld)(k + j + 2);
            j += 2;
            if (j >= (int)r.size()) r.resize(r.size() * 2, 0.0L);
            r[j] = nxt;
            sum += nxt;
            if (j > 20.0L * sqrtk && nxt < 1e-20L * sum) break;
            if (j >= 200000) break;
        }
        int jmax = j;
        ld scale = sqrt((ld)max(1, maxDeg));
        ld prefix = 0.0L;
        dcheb = jmax;
        for (int jj = start; jj <= jmax; jj += 2) {
            prefix += (jj == 0 ? 0.5L : 1.0L) * r[jj];
            ld tail = (sum - prefix) / sum;
            if (tail * bnorm * scale < 1e-7L) { dcheb = jj; break; }
        }
        vector<double> c(dcheb + 1, 0.0);
        for (int jj = start; jj <= dcheb; jj += 2) c[jj] = (double)(((jj == 0 ? 0.5L : 1.0L) * r[jj]) / sum);
        return c;
    }

    // u = T^K e1 for tridiagonal T(alpha[0..D-1], beta[0..D-2]) via Chebyshev series
    vector<double> applyChebT(const vector<double>& alpha, const vector<double>& beta,
                              const vector<double>& c, int dcheb) {
        int D = (int)alpha.size();
        vector<double> u(D, 0.0), v0(D, 0.0), v1(D, 0.0), v2(D, 0.0);
        if (D == 0) return u;
        v0[0] = 1.0;
        for (int i = 0; i < D; i++) u[i] += c[0] * v0[i];
        if (dcheb >= 1) {
            // v1 = T v0
            for (int i = 0; i < D; i++) {
                double s = alpha[i] * v0[i];
                if (i > 0) s += beta[i - 1] * v0[i - 1];
                if (i + 1 < D) s += beta[i] * v0[i + 1];
                v1[i] = s;
            }
            for (int i = 0; i < D; i++) u[i] += c[1] * v1[i];
            for (int j = 2; j <= dcheb; j++) {
                for (int i = 0; i < D; i++) {
                    double s = alpha[i] * v1[i];
                    if (i > 0) s += beta[i - 1] * v1[i - 1];
                    if (i + 1 < D) s += beta[i] * v1[i + 1];
                    v2[i] = 2.0 * s - v0[i];
                }
                if (c[j] != 0.0) for (int i = 0; i < D; i++) u[i] += c[j] * v2[i];
                v0.swap(v1);
                v1.swap(v2);
            }
        }
        return u;
    }

    // y = S^K b via Chebyshev series on S (fallback)
    vector<double> chebS(const vector<double>& b, const vector<double>& c, int dcheb) {
        vector<double> y(n, 0.0), t0 = b, t1(n, 0.0), t2(n, 0.0), w(n, 0.0);
        pool.run([&](int tid) {
            int lo = chunks[tid].first;
            int hi = chunks[tid].second;
            for (int i = lo; i < hi; i++) y[i] += c[0] * t0[i];
        });
        if (dcheb >= 1) {
            matvecS(t0, t1, w);
            pool.run([&](int tid) {
                int lo = chunks[tid].first;
                int hi = chunks[tid].second;
                for (int i = lo; i < hi; i++) y[i] += c[1] * t1[i];
            });
            for (int j = 2; j <= dcheb; j++) {
                double cj = c[j];
                pool.run([&](int tid) {
                    int lo = chunks[tid].first;
                    int hi = chunks[tid].second;
                    for (int i = lo; i < hi; i++) w[i] = t1[i] * invSqrtDeg[i];
                    barrier();
                    for (int i = lo; i < hi; i++) {
                        double sm = 0.0;
                        for (int e = off[i]; e < off[i + 1]; e++) sm += w[adj[e]];
                        t2[i] = 2.0 * (sm * invSqrtDeg[i]) - t0[i];
                        if (cj != 0.0) y[i] += cj * t2[i];
                    }
                });
                t0.swap(t1);
                t1.swap(t2);
            }
        }
        return y;
    }


    // Eigendecomposition of symmetric tridiagonal (alpha diag, beta subdiag) via QL.
    // Returns eigenvalues and weights w_i = (first component of eigenvector i)^2.
    bool tridiagRitz(const vector<double>& alpha, const vector<double>& beta,
                     vector<double>& evals, vector<double>& weights) {
        int D = (int)alpha.size();
        if (D == 0) return false;
        vector<double> d = alpha;
        vector<double> e(D, 0.0);
        for (int i = 0; i + 1 < D; i++) e[i] = beta[i];
        vector<vector<double>> z(D, vector<double>(D, 0.0)); // z[col][row]
        for (int i = 0; i < D; i++) z[i][i] = 1.0;
        const double EPS = 1e-15;
        for (int l = 0; l < D; l++) {
            int iter = 0;
            int m = l;
            do {
                for (m = l; m < D - 1; m++) {
                    double dd = fabs(d[m]) + fabs(d[m + 1]);
                    if (fabs(e[m]) <= EPS * dd) break;
                }
                if (m != l) {
                    if (++iter > 100) return false;
                    double g = (d[l + 1] - d[l]) / (2.0 * e[l]);
                    double r = hypot(g, 1.0);
                    g = d[m] - d[l] + e[l] / (g + (g >= 0 ? r : -r));
                    double s = 1.0, c = 1.0, p = 0.0;
                    bool broke = false;
                    for (int i = m - 1; i >= l; i--) {
                        double f = s * e[i];
                        double bb = c * e[i];
                        r = hypot(f, g);
                        e[i + 1] = r;
                        if (r == 0.0) {
                            d[i + 1] -= p;
                            e[m] = 0.0;
                            broke = true;
                            break;
                        }
                        s = f / r;
                        c = g / r;
                        g = d[i + 1] - p;
                        r = (d[i] - g) * s + 2.0 * c * bb;
                        p = s * r;
                        d[i + 1] = g + p;
                        g = c * r - bb;
                        for (int kk = 0; kk < D; kk++) {
                            f = z[i + 1][kk];
                            z[i + 1][kk] = s * z[i][kk] + c * f;
                            z[i][kk] = c * z[i][kk] - s * f;
                        }
                    }
                    if (broke) continue;
                    d[l] -= p;
                    e[l] = g;
                    e[m] = 0.0;
                }
            } while (m != l);
        }
        evals = d;
        weights.assign(D, 0.0);
        for (int i = 0; i < D; i++) weights[i] = z[i][0] * z[i][0];
        return true;
    }

    // Upper-bound estimate of ||S^K b||^2/||b||^2 from Ritz values/weights:
    // each Ritz node represents eigenvalues within one node spacing.
    ld ritzVBound(const vector<double>& alpha, const vector<double>& beta) {
        vector<double> evals, weights;
        if (!tridiagRitz(alpha, beta, evals, weights)) return 1.0L;
        int D = (int)evals.size();
        vector<int> idx(D);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int x, int y) { return evals[x] < evals[y]; });
        ld V = 0.0L;
        for (int ii = 0; ii < D; ii++) {
            int i = idx[ii];
            ld th = (ld)evals[i];
            ld spacing = 0.0L;
            if (ii > 0) spacing = max(spacing, th - (ld)evals[idx[ii - 1]]);
            if (ii + 1 < D) spacing = max(spacing, (ld)evals[idx[ii + 1]] - th);
            ld aval = fabsl(th) + spacing;
            ld f;
            if (aval >= 1.0L) f = 1.0L;
            else f = expl(2.0L * (ld)K * logl(aval));
            V += (ld)weights[i] * f;
        }
        return V;
    }

    // y = S^K b via adaptive two-pass Lanczos; returns true on success
    // Raw recurrence: qraw_j has norm beq_j (= beta_{j-1}, with beq_0 = ||b||);
    // unit vector q_j = qraw_j / beq_j. alpha_j = q_j^T S q_j.
    bool lanczosSK(const vector<double>& b, const vector<double>& c, int dcheb,
                   vector<double>& yout) {
        ld bnorm = sqrt(dot(b, b));
        if (bnorm == 0.0L) { yout.assign(n, 0.0); return true; }
        double bn = (double)bnorm;
        vector<double> qraw = b, qprevRaw(n, 0.0), sq(n), w(n), v(n);
        double beq = bn;
        double prevCoeff = 0.0;
        vector<double> alpha, beta;
        alpha.reserve(40000);
        beta.reserve(40000);
        int nActive = 0;
        for (int i = 0; i < n; i++) if (deg[i] > 0) nActive++;
        int Dmax = (int)min<long long>({40000LL, (long long)dcheb + 8000, (long long)max(1, nActive)});
        int checkpoint = min(256, Dmax);
        int deepD = (int)ceil(6.0 * sqrt((double)K));
        int j = 0;
        double scaleX = sqrt((double)max(1, maxDeg));
        vector<ld> partial(pool.P, 0.0L);
        double al = 0.0, be = 0.0;
        while (true) {
            // one Lanczos step in a single dispatch with internal barriers
            pool.run([&](int tid) {
                int lo = chunks[tid].first;
                int hi = chunks[tid].second;
                double inv = 1.0 / beq;
                for (int i = lo; i < hi; i++) w[i] = qraw[i] * inv * invSqrtDeg[i];
                barrier();
                ld s = 0.0L;
                for (int i = lo; i < hi; i++) {
                    double sm = 0.0;
                    for (int e = off[i]; e < off[i + 1]; e++) sm += w[adj[e]];
                    sq[i] = sm * invSqrtDeg[i];
                    s += (ld)qraw[i] * (ld)sq[i];
                }
                partial[tid] = s;
                barrier();
                if (tid == 0) {
                    ld dsum = 0.0L;
                    for (ld x : partial) dsum += x;
                    al = (double)(dsum / (ld)beq);
                }
                barrier();
                double gamma = al / beq;
                ld s2 = 0.0L;
                for (int i = lo; i < hi; i++) {
                    double val = sq[i] - prevCoeff * qprevRaw[i] - gamma * qraw[i];
                    v[i] = val;
                    s2 += (ld)val * (ld)val;
                }
                partial[tid] = s2;
                barrier();
                if (tid == 0) {
                    ld ss = 0.0L;
                    for (ld x : partial) ss += x;
                    be = (double)sqrt(ss);
                }
            });
            alpha.push_back(al);
            beta.push_back(be);
            j++;
            int D = j;
            bool exact = (be <= 1e-12);
            if (exact || D == checkpoint || D >= Dmax) {
                vector<double> betaT(beta.begin(), beta.begin() + max(0, D - 1));
                bool deepEnough = D >= deepD;
                bool wOk = false;
                vector<double> u;
                if (!exact && D <= 512) {
                    ld Vb = ritzVBound(alpha, betaT);
                    ld boundV = sqrt(16.0L * Vb + 1e-18L) * bnorm * (ld)scaleX;
                    wOk = boundV < 0.005L;
                }
                if (exact || wOk || deepEnough || D >= Dmax || (ld)D >= 2.0L * sqrt((ld)K)) {
                    u = applyChebT(alpha, betaT, c, dcheb);
                    if (!exact && !wOk && (ld)D >= 2.0L * sqrt((ld)K)) {
                        ld V = 0.0L;
                        for (double val : u) V += (ld)val * (ld)val;
                        ld boundV = sqrt(16.0L * V + 1e-18L) * bnorm * (ld)scaleX;
                        wOk = boundV < 0.005L;
                        if (!wOk && boundV > 0.02L && nActive > dcheb) return false; // Chebyshev fallback is cheaper
                    }
                }
                if (exact || wOk || deepEnough || D >= Dmax) {
                    int Dh = max(1, D / 2);
                    vector<double> uh;
                    if (!exact && !wOk && Dh < D) {
                        vector<double> alphaH(alpha.begin(), alpha.begin() + Dh);
                        vector<double> betaH(beta.begin(), beta.begin() + max(0, Dh - 1));
                        uh = applyChebT(alphaH, betaH, c, dcheb);
                    }
                    vector<double> res(n, 0.0), resH(n, 0.0);
                    vector<double> qqraw = b, qqprevRaw(n, 0.0), ssq(n), ww(n), vv(n);
                    double bbeq = bn;
                    double prevCoeff2 = 0.0;
                    for (int jj = 0; jj < D; jj++) {
                        double wj = bn * u[jj] / bbeq;
                        double wjh = (jj < Dh && !uh.empty()) ? bn * uh[jj] / bbeq : 0.0;
                        bool last = (jj + 1 >= D);
                        double gammaj = alpha[jj] / bbeq;
                        pool.run([&](int tid) {
                            int lo = chunks[tid].first;
                            int hi = chunks[tid].second;
                            for (int i = lo; i < hi; i++) {
                                res[i] += wj * qqraw[i];
                                if (wjh != 0.0) resH[i] += wjh * qqraw[i];
                            }
                            if (last) return;
                            barrier();
                            double inv = 1.0 / bbeq;
                            for (int i = lo; i < hi; i++) ww[i] = qqraw[i] * inv * invSqrtDeg[i];
                            barrier();
                            for (int i = lo; i < hi; i++) {
                                double sm = 0.0;
                                for (int e = off[i]; e < off[i + 1]; e++) sm += ww[adj[e]];
                                ssq[i] = sm * invSqrtDeg[i];
                            }
                            barrier();
                            for (int i = lo; i < hi; i++)
                                vv[i] = ssq[i] - prevCoeff2 * qqprevRaw[i] - gammaj * qqraw[i];
                        });
                        if (last) break;
                        prevCoeff2 = beta[jj] / bbeq;
                        qqprevRaw.swap(qqraw);
                        qqraw.swap(vv);
                        bbeq = beta[jj];
                    }
                    if (exact || wOk) { yout = res; return true; }
                    ld maxdiff = 0.0L;
                    vector<ld> pd(pool.P, 0.0L);
                    pool.run([&](int tid) {
                        int lo = chunks[tid].first;
                        int hi = chunks[tid].second;
                        ld mx = 0.0L;
                        for (int i = lo; i < hi; i++) {
                            ld d = fabsl((ld)sqrtDeg[i] * ((ld)res[i] - (ld)resH[i]));
                            if (d > mx) mx = d;
                        }
                        pd[tid] = mx;
                    });
                    for (ld x : pd) maxdiff = max(maxdiff, x);
                    if ((maxdiff < 0.02L && deepEnough) || D >= nActive) { yout = res; return true; }
                    if (deepEnough) return false; // Chebyshev fallback
                    if (D >= Dmax) return false;
                }
                if (D >= Dmax) return false;
                {
                    int nxt = min(checkpoint * 2, Dmax);
                    int Dv = (int)ceil(2.0 * sqrt((double)K));
                    if (D < Dv && nxt > Dv) nxt = Dv;
                    if (D < deepD && nxt > deepD) nxt = deepD;
                    checkpoint = nxt;
                }
            }
            prevCoeff = be / beq;
            qprevRaw.swap(qraw);
            qraw.swap(v);
            beq = be;
        }
    }

    vector<ld> solveCase(const vector<ld>& aIn) {
        vector<ld> a(n);
        for (int i = 0; i < n; i++) a[i] = aIn[permOrder[i]];
        vector<ld> x(n, 0.0L);
        if (K == 0) return a;
        if (K <= 4000) {
            vector<double> cur(n), nxt(n), w(n);
            for (int i = 0; i < n; i++) cur[i] = (double)a[i];
            for (long long step = 0; step < K; step++) {
                pool.run([&](int tid) {
                    int lo = chunks[tid].first;
                    int hi = chunks[tid].second;
                    for (int i = lo; i < hi; i++) w[i] = deg[i] > 0 ? cur[i] / deg[i] : 0.0;
                });
                pool.run([&](int tid) {
                    int lo = chunks[tid].first;
                    int hi = chunks[tid].second;
                    for (int i = lo; i < hi; i++) {
                        if (deg[i] == 0) { nxt[i] = cur[i]; continue; }
                        double s = 0.0;
                        for (int e = off[i]; e < off[i + 1]; e++) s += w[adj[e]];
                        nxt[i] = s;
                    }
                });
                cur.swap(nxt);
            }
            for (int i = 0; i < n; i++) x[i] = cur[i];
            return x;
        }
        // components + bipartiteness
        vector<int> comp(n, -1), color(n, 0);
        vector<int> stack;
        vector<ld> bperp(n, 0.0L);
        vector<ld> xpar(n, 0.0L);
        int ncomp = 0;
        vector<int> members;
        for (int s0 = 0; s0 < n; s0++) {
            if (comp[s0] != -1) continue;
            members.clear();
            stack.clear();
            stack.push_back(s0);
            comp[s0] = ncomp;
            color[s0] = 0;
            bool bip = true;
            size_t head = 0;
            while (head < stack.size()) {
                int u = stack[head++];
                members.push_back(u);
                for (int e = off[u]; e < off[u + 1]; e++) {
                    int to = adj[e];
                    if (comp[to] == -1) {
                        comp[to] = ncomp;
                        color[to] = color[u] ^ 1;
                        stack.push_back(to);
                    } else if (color[to] == color[u]) {
                        bip = false;
                    }
                }
            }
            ncomp++;
            if (members.size() == 1 && deg[s0] == 0) {
                xpar[s0] = a[s0];
                bperp[s0] = 0.0L;
                continue;
            }
            ld Mc = 0.0L, ML = 0.0L, MR = 0.0L;
            long long mc = 0;
            for (int u : members) {
                Mc += a[u];
                mc += deg[u];
                if (color[u] == 0) ML += a[u]; else MR += a[u];
            }
            mc /= 2;
            ld parity = (K % 2 == 0) ? 1.0L : -1.0L;
            for (int u : members) {
                ld sgn = color[u] == 0 ? 1.0L : -1.0L;
                ld base = (ld)deg[u] * Mc / (2.0L * (ld)mc);
                ld par = bip ? (ML - MR) * parity * sgn * (ld)deg[u] / (2.0L * (ld)mc) : 0.0L;
                xpar[u] = base + par;
                ld sub = base + (bip ? (ML - MR) * sgn * (ld)deg[u] / (2.0L * (ld)mc) : 0.0L);
                bperp[u] = (a[u] - sub) / (ld)sqrtDeg[u];
            }
        }
        vector<double> b(n);
        for (int i = 0; i < n; i++) b[i] = (double)bperp[i];
        ld bnorm = sqrt(dot(b, b));
        vector<double> y;
        if (bnorm == 0.0L) {
            y.assign(n, 0.0);
        } else {
            int dcheb = 0;
            vector<double> c = chebCoeffs(dcheb, bnorm);
            bool ok = lanczosSK(b, c, dcheb, y);
            if (!ok) y = chebS(b, c, dcheb);
        }
        for (int i = 0; i < n; i++) x[i] = xpar[i] + (ld)sqrtDeg[i] * (ld)y[i];
        return x;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    unsigned hc = thread::hardware_concurrency();
    int nthreads = hc == 0 ? 1 : (int)min(4u, hc);
    ostringstream out;
    for (int tc = 0; tc < t; tc++) {
        int n, m;
        long long k;
        cin >> n >> m >> k;
        vector<pair<int,int>> edges;
        edges.reserve(max(0, m));
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            if (u > v) swap(u, v);
            edges.push_back({u, v});
        }
        vector<ld> a(n);
        for (int i = 0; i < n; i++) { long long v; cin >> v; a[i] = (ld)v; }
        Solver solver(n, k, edges, nthreads);
        vector<ld> x = solver.solveCase(a);
        vector<ld> sorted = x;
        sort(sorted.begin(), sorted.end(), greater<ld>());
        int cnt = min(5, n);
        for (int i = 0; i < cnt; i++) {
            long long r = (long long)floor(sorted[i] + 0.5L);
            if (i) out << ' ';
            out << r;
        }
        out << "\n";
    }
    const char* op = getenv("OUTPUT_PATH");
    if (op) {
        ofstream fout(op);
        fout << out.str();
    } else {
        cout << out.str();
    }
    return 0;
}
