import java.io.BufferedInputStream
import java.util.Arrays
import kotlin.math.max

private const val MOD = 998244353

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
        do c = readByte() while (c <= 32)
        var sgn = 1
        if (c == '-'.code) {
            sgn = -1
            c = readByte()
        }
        var x = 0
        while (c > 32) {
            x = x * 10 + (c - '0'.code)
            c = readByte()
        }
        return x * sgn
    }
}

private class IntList(cap: Int = 16) {
    private var a = IntArray(cap)
    var size = 0
        private set

    fun add(x: Int) {
        if (size == a.size) a = a.copyOf(a.size shl 1)
        a[size++] = x
    }

    fun toArray(): IntArray = a.copyOf(size)
}

private fun addMod(dst: IntArray, idx: Int, v: Int) {
    var s = dst[idx] + v
    if (s >= MOD) s -= MOD
    dst[idx] = s
}

private fun mulMod(a: Int, b: Int): Int = ((a.toLong() * b) % MOD).toInt()

fun main() {
    val fs = FastScanner()
    val n = fs.nextInt()
    val m = fs.nextInt()
    val c = IntArray(m + 1)
    for (i in 1..m) c[i] = fs.nextInt()

    // omega[x] = number of prime factors with multiplicity
    val MAXV = 50
    val omega = IntArray(MAXV + 1)
    for (x in 1..MAXV) {
        var t = x
        var cnt = 0
        var p = 2
        while (p * p <= t) {
            while (t % p == 0) {
                t /= p
                cnt++
            }
            p++
        }
        if (t > 1) cnt++
        omega[x] = cnt
    }

    // dist[u][v] = Omega(u/g) + Omega(v/g)
    val dist = IntArray(51 * 51)
    var maxDist = 0
    for (u in 1..MAXV) {
        for (v in 1..MAXV) {
            var a = u
            var b = v
            while (b != 0) {
                val r = a % b
                a = b
                b = r
            }
            val g = a
            val d = omega[u / g] + omega[v / g]
            dist[u * 51 + v] = d
            if (d > maxDist) maxDist = d
        }
    }

    val L = maxDist - 1 // for values <= 50, this becomes 7
    val BASE = 9        // digits 0..8
    var keyspace = 1
    repeat(L) { keyspace *= BASE }
    val FM = 1 shl L

    // enumerate canonical states (restricted-growth strings with 0 allowed)
    val idOfKey = IntArray(keyspace) { -1 }
    val statesList = IntList(6000)
    val digits = IntArray(L)

    fun encode(arr: IntArray): Int {
        var key = 0
        for (i in 0 until L) key = key * BASE + arr[i]
        return key
    }

    fun dfs(pos: Int, mx: Int) {
        if (pos == L) {
            val key = encode(digits)
            if (idOfKey[key] == -1) {
                idOfKey[key] = statesList.size
                statesList.add(key)
            }
            return
        }
        for (x in 0..(mx + 1)) {
            digits[pos] = x
            dfs(pos + 1, max(mx, x))
        }
    }

    dfs(0, 0)

    val states = statesList.toArray()
    val S = states.size
    val startId = idOfKey[0]

    // per-state data
    val K = IntArray(S)
    val posMask = IntArray(S * 8)          // posMask[si*8 + label] => bitmask over positions 0..L-1
    val nxt0 = IntArray(S)
    val nxtNew = IntArray(S)
    val nxtLabel = IntArray(S * 8) { -1 }  // nxtLabel[si*8 + t], t=1..7
    val allowed = ByteArray(S * FM)        // allowed[si*FM + fm] => bitset over labels 1..k

    val tmpDigits = IntArray(L)
    val raw = IntArray(L)
    val can = IntArray(L)
    val mp = IntArray(9)

    fun decodeKey(key0: Int, out: IntArray) {
        var key = key0
        for (i in L - 1 downTo 0) {
            out[i] = key % BASE
            key /= BASE
        }
    }

    fun canonicalize(rawArr: IntArray, outArr: IntArray) {
        Arrays.fill(mp, 0)
        var nxt = 1
        for (i in 0 until L) {
            val x = rawArr[i]
            if (x == 0) {
                outArr[i] = 0
            } else {
                var v = mp[x]
                if (v == 0) {
                    v = nxt++
                    mp[x] = v
                }
                outArr[i] = v
            }
        }
    }

    for (si in 0 until S) {
        decodeKey(states[si], tmpDigits)

        var k = 0
        for (i in 0 until L) {
            val d = tmpDigits[i]
            if (d > k) k = d
            if (d != 0) {
                posMask[si * 8 + d] = posMask[si * 8 + d] or (1 shl i)
            }
        }
        K[si] = k

        // common shifted prefix
        for (i in 0 until L - 1) raw[i] = tmpDigits[i + 1]

        fun makeNext(s: Int): Int {
            raw[L - 1] = s
            canonicalize(raw, can)
            val key = encode(can)
            return idOfKey[key]
        }

        nxt0[si] = makeNext(0)
        nxtNew[si] = makeNext(k + 1)
        for (t in 1..k) {
            nxtLabel[si * 8 + t] = makeNext(t)
        }

        // allowed table
        for (fm in 0 until FM) {
            var am = 0
            for (t in 1..k) {
                if ((posMask[si * 8 + t] and fm) == 0) {
                    am = am or (1 shl (t - 1))
                }
            }
            allowed[si * FM + fm] = am.toByte()
        }
    }

    var dp = IntArray(S)
    var ndp = IntArray(S)
    dp[startId] = 1

    for (i in 1..m) {
        Arrays.fill(ndp, 0)

        // forbidden positions in the previous window [i-L .. i-1]
        var fm = 0
        val lim = minOf(L, i - 1)
        for (d in 1..lim) {
            val need = dist[c[i - d] * 51 + c[i]]
            if (d < need) {
                fm = fm or (1 shl (L - d)) // position of (i-d) in window
            }
        }

        val canNonZero = omega[c[i]] <= i

        for (si in 0 until S) {
            val cur = dp[si]
            if (cur == 0) continue

            addMod(ndp, nxt0[si], cur)

            if (!canNonZero) continue

            val k = K[si]

            var am = allowed[si * FM + fm].toInt() and 0xFF
            while (am != 0) {
                val low = am and -am
                val bit = Integer.numberOfTrailingZeros(am)
                val t = bit + 1
                addMod(ndp, nxtLabel[si * 8 + t], cur)
                am = am xor low
            }

            val ways = n - k
            if (ways > 0) {
                addMod(ndp, nxtNew[si], mulMod(cur, ways))
            }
        }

        val tmp = dp
        dp = ndp
        ndp = tmp
    }

    var ans = 0
    for (v in dp) {
        ans += v
        if (ans >= MOD) ans -= MOD
    }
    print(ans)
}