import sys

MOD = 1_000_000_007

# Pure column-class states: 0=all pairs 00, 1=all 01, 2=all 10, 3=all 11.
# PURE_NEXT[state][u] = next state when the shared triple-sum is u (or -1).
PURE_NEXT = [
    [0, 1, -1],
    [-1, 2, 3],
    [-1, 0, 1],
    [-1, -1, 2],
]

# Flexible class patterns (which pair types appear):
# 0={00,01}, 1={00,10}, 2={01,10}, 3={01,11}, 4={10,11}.
# FLEX_NEXT[pattern][u] for u in {1, 2} (u=0 is impossible for flexible classes).
FLEX_NEXT = [
    {1: 2},
    {1: 0},
    {1: 1, 2: 3},
    {2: 4},
    {2: 2},
]

COMPOSITIONS = [(2, 0, 0), (0, 2, 0), (0, 0, 2), (1, 1, 0), (1, 0, 1), (0, 1, 1)]


def build_tables(max_steps):
    # Three pure classes: state is (s0, s1, s2), encoded base 4.
    pure3 = [0] * (max_steps + 1)
    dp = [1] * 64
    for step in range(1, max_steps + 1):
        nxt = [0] * 64
        for code in range(64):
            value = dp[code]
            if not value:
                continue
            s0, rem = divmod(code, 16)
            s1, s2 = divmod(rem, 4)
            states = (s0, s1, s2)
            for comp in COMPOSITIONS:
                new_states = []
                valid = True
                for cls in range(3):
                    ns = PURE_NEXT[states[cls]][comp[cls]]
                    if ns < 0:
                        valid = False
                        break
                    new_states.append(ns)
                if valid:
                    ncode = new_states[0] * 16 + new_states[1] * 4 + new_states[2]
                    nxt[ncode] = (nxt[ncode] + value) % MOD
        dp = nxt
        pure3[step] = sum(dp) % MOD

    # Two pure classes plus one class forced to u=1: state (sA, sB).
    pure2 = [0] * (max_steps + 1)
    dp = [1] * 16
    for step in range(1, max_steps + 1):
        nxt = [0] * 16
        for code in range(16):
            value = dp[code]
            if not value:
                continue
            s_a, s_b = divmod(code, 4)
            for u_a, u_b in ((0, 1), (1, 0)):
                na = PURE_NEXT[s_a][u_a]
                nb = PURE_NEXT[s_b][u_b]
                if na >= 0 and nb >= 0:
                    nxt[na * 4 + nb] = (nxt[na * 4 + nb] + value) % MOD
        dp = nxt
        pure2[step] = sum(dp) % MOD

    # Two pure classes plus one flexible class: state (pattern, sA, sB).
    flex = [0] * (max_steps + 1)
    dp = [1] * 80
    for step in range(1, max_steps + 1):
        nxt = [0] * 80
        for code in range(80):
            value = dp[code]
            if not value:
                continue
            pattern, rem = divmod(code, 16)
            s_a, s_b = divmod(rem, 4)
            for flex_u, u_a, u_b in ((1, 0, 1), (1, 1, 0), (2, 0, 0)):
                npat = FLEX_NEXT[pattern].get(flex_u, -1)
                na = PURE_NEXT[s_a][u_a]
                nb = PURE_NEXT[s_b][u_b]
                if npat >= 0 and na >= 0 and nb >= 0:
                    ncode = npat * 16 + na * 4 + nb
                    nxt[ncode] = (nxt[ncode] + value) % MOD
        dp = nxt
        flex[step] = sum(dp) % MOD

    return pure3, pure2, flex


def solve() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    query_count = data[0]
    queries = []
    max_m = 3
    pos = 1
    for _ in range(query_count):
        m, n = data[pos], data[pos + 1]
        pos += 2
        queries.append((m, n))
        max_m = max(max_m, m)

    pure3, pure2, flex = build_tables(max_m - 2)

    max_c = 334
    pow2 = [1] * (max_c + 1)
    pow3 = [1] * (max_c + 1)
    for i in range(1, max_c + 1):
        pow2[i] = pow2[i - 1] * 2 % MOD
        pow3[i] = pow3[i - 1] * 3 % MOD
    # A(c): assignments using exactly the three pair types {00,01,10} (or {01,10,11}).
    # B(c): assignments using exactly two fixed pair types.
    weight_a = [(pow3[c] - 3 * pow2[c] + 3) % MOD for c in range(max_c + 1)]
    weight_b = [(pow2[c] - 2) % MOD for c in range(max_c + 1)]

    answers = []
    for m, n in queries:
        steps = m - 2
        counts = [(n + 2) // 3, (n + 1) // 3, n // 3]
        a_vals = [weight_a[c] for c in counts]
        b_vals = [weight_b[c] for c in counts]
        sum_a = sum(a_vals) % MOD
        sum_b = sum(b_vals) % MOD
        pair_a = (a_vals[0] * a_vals[1] + a_vals[1] * a_vals[2] + a_vals[2] * a_vals[0]) % MOD
        pair_b = (b_vals[0] * b_vals[1] + b_vals[1] * b_vals[2] + b_vals[2] * b_vals[0]) % MOD
        cross = (sum_a * sum_b - sum(a_vals[i] * b_vals[i] for i in range(3))) % MOD
        total = (
            pure3[steps]
            + pure2[steps] * sum_a
            + sum_a
            + flex[steps] * sum_b
            + pair_a
            + 3 * cross
            + 9 * pair_b
        ) % MOD
        answers.append(str(total))
    sys.stdout.write("\n".join(answers))


if __name__ == "__main__":
    solve()
