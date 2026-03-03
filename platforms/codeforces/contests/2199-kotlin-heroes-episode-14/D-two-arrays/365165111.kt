import java.io.BufferedInputStream
import kotlin.math.max
import kotlin.math.min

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
        if (c == '-'.code) { sgn = -1; c = readByte() }
        var x = 0
        while (c > 32) {
            x = x * 10 + (c - '0'.code)
            c = readByte()
        }
        return x * sgn
    }
}

private const val EMPTY = Long.MIN_VALUE

private class LongHashSet(expected: Int) {
    private val cap: Int
    private val mask: Int
    private val keys: LongArray

    init {
        var c = 1
        var need = max(4, expected * 2)
        while (c < need) c = c shl 1
        cap = c
        mask = cap - 1
        keys = LongArray(cap) { EMPTY }
    }

    private fun mix64(x0: Long): Int {
        var x = x0
        x = x xor (x ushr 33)
        x *= -0xae502812aa7333L
        x = x xor (x ushr 33)
        x *= -0x3b314601e57a13adL
        x = x xor (x ushr 33)
        return x.toInt()
    }

    fun add(v: Long) {
        var i = mix64(v) and mask
        while (true) {
            val k = keys[i]
            if (k == EMPTY) { keys[i] = v; return }
            if (k == v) return
            i = (i + 1) and mask
        }
    }

    fun contains(v: Long): Boolean {
        var i = mix64(v) and mask
        while (true) {
            val k = keys[i]
            if (k == EMPTY) return false
            if (k == v) return true
            i = (i + 1) and mask
        }
    }
}

private data class Range(val lo: Int, val hi: Int, val par: Int)

private fun rangeFor(cnt: Int): Range {
    if (cnt == 0) return Range(0, 0, 0)
    if (cnt <= 2) return Range(cnt, cnt, cnt and 1)
    val lo = if ((cnt and 1) == 1) 1 else 2
    return Range(lo, cnt, cnt and 1)
}

private fun closestInSet(r: Range, v: Int): Int {
    if (v <= r.lo) return r.lo
    if (v >= r.hi) return r.hi
    var x = v
    if ((x and 1) != r.par) x--
    if (x < r.lo) x += 2
    return x
}

private fun distToSet(r: Range, x: Int): Int {
    if (x < r.lo) return r.lo - x
    if (x > r.hi) return x - r.hi
    return if ((x and 1) == r.par) 0 else 1
}

private fun minDist(a: Range, b: Range): Int {
    var best = Int.MAX_VALUE

    val candA = intArrayOf(a.lo, a.hi, closestInSet(a, b.lo), closestInSet(a, b.hi))
    for (x in candA) best = min(best, distToSet(b, x))

    val candB = intArrayOf(b.lo, b.hi, closestInSet(b, a.lo), closestInSet(b, a.hi))
    for (x in candB) best = min(best, distToSet(a, x))

    return best
}

private fun isGood(L: Int, E: Int, G: Int): Boolean {
    val rL = rangeFor(L)
    val rG = rangeFor(G)
    val d = minDist(rL, rG)
    return d <= E - 1
}

private fun collectGoodValues(arr: IntArray): LongHashSet {
    val n = arr.size
    val set = LongHashSet(n)
    var i = 0
    while (i < n) {
        val v = arr[i]
        var j = i
        while (j < n && arr[j] == v) j++
        val E = j - i
        val L = i
        val G = n - j
        if (isGood(L, E, G)) set.add(v.toLong())
        i = j
    }
    return set
}

fun main() {
    val fs = FastScanner()
    val t = fs.nextInt()
    val sb = StringBuilder()

    repeat(t) {
        val n = fs.nextInt()
        val m = fs.nextInt()
        val a = IntArray(n)
        val b = IntArray(m)
        for (i in 0 until n) a[i] = fs.nextInt()
        for (i in 0 until m) b[i] = fs.nextInt()

        val goodA = collectGoodValues(a)

        var ok = false
        var i = 0
        while (i < m && !ok) {
            val v = b[i]
            var j = i
            while (j < m && b[j] == v) j++
            val E = j - i
            val L = i
            val G = m - j
            if (goodA.contains(v.toLong()) && isGood(L, E, G)) ok = true
            i = j
        }

        sb.append(if (ok) "YES" else "NO").append('\n')
    }

    print(sb.toString())
}