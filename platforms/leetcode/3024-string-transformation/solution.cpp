class Solution {
public:
    int numberOfWays(string s, string t, long long k) {
        // s, t same length

        // can remove a suffix of s of length l and prepend to the start of s
        // return ways to transform s to t in exactly k operations

        // oof

        // is it even possible? t must be an anagram of s at minimum
        // s, t 2e5 chars
        // k <= 1e15 (yikes)

        // abcd  -> dabc -> cdab (1, 1)
        // cdab

        // abcd -> bcda -> cdab (3, 3)

        // probably combinatorics, but how??
        // wlog the first and last chars have to match
        // so after the last operation we need some index of t[0] in s to be at the first position

        // L R => R L => L R
        // so in complementary operations we can accomplish nothing
        // there are MANY such complementary operations --> hence massive number of combinations for big k

        // so perhaps we can restrict ourselves to non-trivial operation sequences
        // then scatter in excess operations via pairs

        // // if t is not a permutation of s then it's impossible
        // vector<int> diff(26);
        // for (const auto& c : s) ++diff[c-'a'];
        // for (const auto& c : t) --diff[c-'a'];
        // for (const auto& d : diff) if (d != 0) return 0;

        // L M R ==> R L M => M R L => L M R (1 / 1 1 / 1 1 1) ; 1 1 1 for three pieces is idempotent
        // so valid choices are 1 / 1 1 / 2
        //  L M R => R L M (1) => M R L (1 1)  // swap first last, move middle last or first
        //  M R L (2)

        // so we can add blocks too, e.g. 11 pattern is same as 2; 111 21 12 3(illegal) are no-ops

        // what this means perhaps is we can only achieve a cyclic permutation of s!

        //                      [-------------------|----]
        //                |----][-------------------         // one op
        //                      |----][-------------------         // one op
        // yes!
        // so if s is a ROTATION of t then it is possible, except maybe s==t and k==1 edge cases and such

        // classic is rotation: search for s in t+t, if it exists yay, otherwise return 0
        //    need to get the "rotation index" k

        // then from there we need the total ways to add values v1, v2, .. in 1..n-1  such that v1 + v2 + ... + vk % N == k

        // how?? maybe we assert the number of ways to achieve the rotation without wrapping around
        // then count the number of no-ops we can do?

        // or maybe we can count ways for 1 op, 2 ops, 4 opts, etc. then binary lift our way to the answer?

        // for some insight: 1..5 mod 6        --> every value except 0 % 6
        //    k  \  0   1   2   3   4   5
        //    1     0   1   1   1   1   1    1
        //    2     5   4   4   4   4   4    5*1-1 = 4
        //    3     20  21  21  21  21  21   5*4+1 = 21
        //    4     105 104 104 104 104 104  5*4+1
        //
        // now how do we simulate this? O(k) DP for 0, !0 still too expensive
        //   but the tx matrix is feasible, can use binary scale and square 

        // 0 !0  starts at 0 1  for k=1
        // for any N: 0 is ways[0,  k] = ways[!0, k-1]*(k-1)
        //           !0 is ways[!0, k] = ways[!0, k-1]*(k-2) + ways[0, k-1]
        //
        //     so the matrix is ways[*, k] = 0   k-1
        //                                   1   k-2
        // WAIT: above is wrong; it's 0..N-1, not 0..k-1

        //    a b     e f
        //    c d     g h

        const int N = s.size();

        // with zero operations
        //    can find cyclic permutation offsets needed to make s into t
        //       if s == t: 0
        //       if s can be found in t+t at 1: means we took s[1:] and moved to front
        //                                   2:               s[2:]
        //
        // so the pattern is nastier than I thought :(
        // e.g.
        //       1 0 0 0 0 1 0 0 0 1 0 0 1 0 0 0 1 0 0 0 1 0 1 1 1 0 0 0 0 0 // mark indices of valid permutations
        //
        // wait: but Tk is still okay, it counts ways to achieve any cyclic permutation, and the counts are indeed identical for all !0 offsets
        // b/c if there are ways[!0, k] to get any nonzero offset
        // and e.g. 12 nonzero offsets work
        // then we need 12 * get<2>(Tk)

        // WE NEED TO SUM WAYS ACCORDING TO THE MULTIPLICITY OF of !0 PERMUTATION INDICES
        // --> so look for s in t+t reusing information --> KMP
        // JESUS CHRIST
        // fine.

        bool zeroOffset = false;
        int nonzeroOffsets = 0;
        vector<int> prefix { 0 };
        prefix.reserve(N+1);
        int p = 0;
        for (int i = 1; i < N; ++i) {
            while (p > 0 && s[p] != s[i]) p = prefix[p-1]; // while we can't extend p by one, i.e. s[p] doesn't match: roll back prefix
            p += s[p] == s[i]; // adv. prefix if possible
            prefix.push_back(p);
        }
        prefix.push_back(p); // if we advance to end of string, to find more matches, roll back to longest prefix that is a suffix of the whole string

        p = 0;
        for (int i = 0; i < 2*N-1; ++i) {
            while (p > 0 && s[p] != t[i%N]) p = prefix[p-1];
            p += s[p] == t[i%N];
            if (p == N) {
                if (i-N+1 == 0) zeroOffset = true;
                else ++nonzeroOffsets;
                p = prefix.back();
            }
        }

        if (!zeroOffset && !nonzeroOffsets) return 0;

        // 2x2 matrix multiplication
        constexpr long long M = 1e9+7;
        using ll = long long;
        using m22 = tuple<ll, ll, ll, ll>;
        const auto mult = [&](const m22& M1, const m22& M2) -> m22 {
            const auto& [a, b, c, d] = M1;
            const auto& [e, f, g, h] = M2;
            return { (a*e+b*g)%M, (a*f+b*h)%M, (c*e+d*g)%M, (c*f+d*h)%M };
        };

        // find Tk = T1**k, transforming ways mod M
        long long e = k;
        m22 Tp = { 0, N-1, 1, N-2 }; // transition matrix
        m22 Tk = { 1, 0, 0, 1 }; // I_2
        while (e) {
            if (e&1) Tk = mult(Tk, Tp);
            Tp = mult(Tp, Tp);
            e >>= 1;
        }
        
        return (1LL*zeroOffset*get<0>(Tk) + 1LL*nonzeroOffsets*get<2>(Tk)%M) % M;
    }
};
