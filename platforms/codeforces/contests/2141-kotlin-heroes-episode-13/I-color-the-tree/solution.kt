import java.io.BufferedInputStream
import kotlin.math.min

private const val MOD = 998244353
private const val K = 17
private const val N = K * 2

private fun addMod(a: Int, b: Int): Int {
    var s = a + b
    if (s >= MOD) s -= MOD
    return s
}
private fun mulMod(a: Int, b: Int): Int = ((a.toLong() * b.toLong()) % MOD).toInt()

private fun modPow(a: Int, e: Int): Int {
    var base = a
    var exp = e
    var res = 1
    while (exp > 0) {
        if ((exp and 1) == 1) res = mulMod(res, base)
        base = mulMod(base, base)
        exp = exp ushr 1
    }
    return res
}

private data class State(
    var unpaired: Int,
    var unpairedLess: Int,
    var pairedLess: Int,
    var flag: Int,
    var ways: Int
)

private fun stateLess(a: State, b: State): Boolean {
    if (a.unpaired != b.unpaired) return a.unpaired < b.unpaired
    if (a.unpairedLess != b.unpairedLess) return a.unpairedLess < b.unpairedLess
    if (a.pairedLess != b.pairedLess) return a.pairedLess < b.pairedLess
    return a.flag < b.flag
}

private fun normalize(v: MutableList<State>) {
    v.sortWith(
        compareBy<State> { it.unpaired }
            .thenBy { it.unpairedLess }
            .thenBy { it.pairedLess }
            .thenBy { it.flag }
    )
    val res = ArrayList<State>(v.size)
    for (s in v) {
        if (s.ways == 0) continue
        if (res.isEmpty() || stateLess(res.last(), s)) {
            res.add(s)
        } else {
            val last = res.last()
            last.ways = addMod(last.ways, s.ways)
        }
    }
    v.clear()
    v.addAll(res)
}

private val fact = IntArray(N)
private val invFact = IntArray(N)
private val g = Array(N) { ArrayList<Int>() }
private val dp = Array(N) { Array(2) { mutableListOf<State>() } }

private fun choose(n: Int, k: Int): Int {
    if (k < 0 || k > n) return 0
    return mulMod(fact[n], mulMod(invFact[k], invFact[n - k]))
}

private fun merge2(x: MutableList<State>, y: MutableList<State>): MutableList<State> {
    val res = mutableListOf<State>()
    for (a in x) for (b in y) {
        val maxLess = min(a.unpairedLess, b.unpairedLess)
        val maxGreater = min(a.unpaired - a.unpairedLess, b.unpaired - b.unpairedLess)
        for (pairLess in 0..maxLess) {
            for (pairGreater in 0..maxGreater) {
                var ways = mulMod(fact[pairLess], fact[pairGreater])
                ways = mulMod(ways, choose(a.unpairedLess, pairLess))
                ways = mulMod(ways, choose(a.unpaired - a.unpairedLess, pairGreater))
                ways = mulMod(ways, choose(b.unpairedLess, pairLess))
                ways = mulMod(ways, choose(b.unpaired - b.unpairedLess, pairGreater))
                ways = mulMod(ways, a.ways)
                ways = mulMod(ways, b.ways)

                var flag = 0
                if (a.unpairedLess > 0 || b.unpairedLess > 0) flag = 1
                if (a.unpairedLess < a.unpaired || b.unpairedLess < b.unpaired) flag = 2

                res.add(
                    State(
                        unpaired = a.unpaired + b.unpaired - 2 * pairLess - 2 * pairGreater,
                        unpairedLess = a.unpairedLess + b.unpairedLess - 2 * pairLess,
                        pairedLess = a.pairedLess + b.pairedLess + pairLess,
                        flag = maxOf(flag, a.flag),
                        ways = ways
                    )
                )
            }
        }
    }
    normalize(res)
    return res
}

private fun mergeDP(a: Array<MutableList<State>>, b: Array<MutableList<State>>): Array<MutableList<State>> {
    val res = arrayOf(mutableListOf<State>(), mutableListOf<State>())
    for (i in 0..1) for (j in 0..1) {
        if (i == 1 && j == 1) continue
        res[i + j].addAll(merge2(a[i], b[j]))
    }
    normalize(res[0]); normalize(res[1])
    return res
}

private fun getDp(list: MutableList<State>, cntLess: Int, flag: Int): Int {
    for (s in list) {
        if (s.unpaired == 0 && s.pairedLess == cntLess && s.flag == flag) return s.ways
    }
    return 0
}

private fun forceSpecial(a: Array<MutableList<State>>): Array<MutableList<State>> {
    val res = arrayOf(mutableListOf<State>(), mutableListOf<State>())
    for (x in a[0]) {
        when (x.flag) {
            0 -> res[1].add(x)
            1 -> {
                res[0].add(x.copy())
                res[1].add(x.copy())
            }
            else -> res[0].add(x)
        }
    }
    for (x in a[1]) res[1].add(x)
    normalize(res[0]); normalize(res[1])
    return res
}

private fun dfs(v: Int, p: Int) {
    val children = ArrayList<Int>()
    for (to in g[v]) if (to != p) {
        dfs(to, v)
        children.add(to)
    }

    if (g[v].size == 1 && v != p) {
        val s1 = State(1, 1, 0, 0, 1)
        val s2 = State(1, 0, 0, 0, 1)
        dp[v][0] = mutableListOf(s1, s2)
        dp[v][1] = mutableListOf()
        normalize(dp[v][0])
        return
    }

    var aux = arrayOf(mutableListOf<State>(), mutableListOf<State>())
    aux[0].add(State(0, 0, 0, 0, 1))
    for (c in children) aux = mergeDP(aux, dp[c])
    val forced = forceSpecial(aux)
    dp[v][0] = forced[0]
    dp[v][1] = forced[1]
}

private class FastScanner {
    private val input = BufferedInputStream(System.`in`)
    private val buffer = ByteArray(1 shl 16)
    private var len = 0
    private var ptr = 0

    private fun readByte(): Int {
        if (ptr >= len) {
            len = input.read(buffer)
            ptr = 0
            if (len <= 0) return -1
        }
        return buffer[ptr++].toInt()
    }

    fun nextInt(): Int {
        var c: Int
        do { c = readByte() } while (c <= 32)
        var sgn = 1
        var x = 0
        var ch = c
        if (ch == '-'.code) {
            sgn = -1
            ch = readByte()
        }
        while (ch > 32) {
            x = x * 10 + (ch - '0'.code)
            ch = readByte()
        }
        return x * sgn
    }
}

fun main() {
    val fs = FastScanner()
    val n = fs.nextInt()

    for (i in 0 until N) g[i].clear()

    repeat(n - 1) {
        val x = fs.nextInt() - 1
        val y = fs.nextInt() - 1
        g[x].add(y)
        g[y].add(x)
    }

    val leaves = ArrayList<Int>()
    val nonLeaves = ArrayList<Int>()
    for (i in 0 until n) {
        if (g[i].size == 1) leaves.add(i) else nonLeaves.add(i)
    }

    fact[0] = 1
    for (i in 1..n) fact[i] = mulMod(fact[i - 1], i)
    for (i in 0..n) invFact[i] = modPow(fact[i], MOD - 2)

    val L = leaves.size
    var ans = 0

    if (L % 2 == 0) {
        val root = nonLeaves[0]
        dfs(root, root)
        ans = mulMod(fact[L / 2], getDp(dp[root][0], 0, 2))
        print("${L / 2} $ans")
    } else {
        print("${(L + 1) / 2} ")
        for (r in leaves) {
            dfs(r, r)
            for (j in 0..(L / 2)) {
                val cur = getDp(dp[r][1], j, 0)
                val ways = mulMod(cur, mulMod(fact[j], fact[L / 2 - j]))
                ans = addMod(ans, ways)
            }
        }
        print(ans)
    }
}
