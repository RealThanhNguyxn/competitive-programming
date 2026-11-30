import java.io.BufferedInputStream
import java.util.Arrays
import kotlin.math.min

private const val MOD = 998244353
private const val MAXK = 300
private const val CAP = 305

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

private class Fenwick(private val n: Int) {
    private val bit = IntArray(n + 1)

    fun add(idx0: Int, delta: Int) {
        var i = idx0 + 1
        while (i <= n) {
            bit[i] += delta
            i += i and -i
        }
    }

    fun sum(idx0: Int): Int { // sum [0..idx0]
        if (idx0 < 0) return 0
        var i = idx0 + 1
        var s = 0
        while (i > 0) {
            s += bit[i]
            i -= i and -i
        }
        return s
    }

    fun total(): Int = sum(n - 1)

    // 1-indexed order statistic: return smallest pos such that prefix >= k; returns 0-based index
    fun kth(k: Int): Int {
        var idx = 0
        var bitMask = 1
        while ((bitMask shl 1) <= n) bitMask = bitMask shl 1

        var curr = 0
        var mask = bitMask
        while (mask != 0) {
            val next = idx + mask
            if (next <= n && curr + bit[next] < k) {
                idx = next
                curr += bit[next]
            }
            mask = mask shr 1
        }
        // idx is largest index with prefix < k in 1-based BIT => answer is idx+1, 0-based => idx
        return idx
    }
}

private fun normMod(x: Long): Int {
    var v = (x % MOD)
    if (v < 0) v += MOD
    return v.toInt()
}

fun main() {
    val fs = FastScanner()
    val n = fs.nextInt()
    val a = IntArray(n)
    for (i in 0 until n) a[i] = fs.nextInt()

    // Precompute C[n][k] for n,k<=300
    val comb = Array(MAXK + 1) { IntArray(MAXK + 1) }
    for (i in 0..MAXK) {
        comb[i][0] = 1
        comb[i][i] = 1
        for (j in 1 until i) {
            val v = comb[i - 1][j - 1] + comb[i - 1][j]
            comb[i][j] = if (v >= MOD) v - MOD else v
        }
    }

    // powBase[j][k] = (n+1-j)^k
    val powBase = Array(MAXK + 1) { IntArray(MAXK + 1) }
    for (j in 0..MAXK) {
        powBase[j][0] = 1
        var base = (n + 1 - j).toLong() % MOD
        if (base < 0) base += MOD
        for (k in 1..MAXK) {
            powBase[j][k] = ((powBase[j][k - 1].toLong() * base) % MOD).toInt()
        }
    }

    // F[r][k] = cnt(r,k) via inclusion-exclusion
    val F = Array(MAXK + 1) { IntArray(MAXK + 1) }
    for (k in 0..MAXK) {
        for (r in 0..MAXK) {
            var s = 0L
            for (j in 0..r) {
                val term = (comb[r][j].toLong() * powBase[j][k]) % MOD
                if ((j and 1) == 1) s -= term else s += term
            }
            F[r][k] = normMod(s)
        }
    }

    val sizeVal = n + 1 // values 0..n
    val present = BooleanArray(sizeVal)

    // Fenwick marks "missing" values among 0..n (1 = missing, 0 = present)
    val fw = Fenwick(sizeVal)
    for (v in 0 until sizeVal) fw.add(v, 1)

    // Keep first min(CAP, missingCount) missing values in sorted IntArray
    val first = IntArray(CAP)
    var firstSize = min(CAP, sizeVal)
    for (i in 0 until firstSize) first[i] = i

    var missingCount = sizeVal
    var kUnknown = 0

    fun refillFirst() {
        val need = min(CAP, missingCount)
        while (firstSize < need) {
            val order = if (firstSize == 0) 1 else (fw.sum(first[firstSize - 1]) + 1)
            if (order > missingCount) break
            first[firstSize] = fw.kth(order)
            firstSize++
        }
    }

    val sb = StringBuilder(n * 3)
    for (i in 0 until n) {
        val x = a[i]
        if (x == -1) {
            kUnknown++
        } else if (x in 0..n && !present[x]) {
            present[x] = true
            fw.add(x, -1)
            missingCount--

            val idx = Arrays.binarySearch(first, 0, firstSize, x)
            if (idx >= 0) {
                // remove x from first[]
                for (p in idx until firstSize - 1) first[p] = first[p + 1]
                firstSize--
                refillFirst()
            }
        }

        val rr = min(kUnknown, missingCount) // only r<=k matters
        var ans = 0L
        for (r in 0..rr) {
            val start = if (r == 0) 0 else first[r - 1]
            val end = if (r == missingCount) (n + 1) else first[r]
            val len = end - start
            ans += len.toLong() * F[r][kUnknown].toLong()
        }
        val out = (ans % MOD).toInt()
        if (i > 0) sb.append(' ')
        sb.append(out)
    }

    print(sb.toString())
}