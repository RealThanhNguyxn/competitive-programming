import java.io.BufferedInputStream
import kotlin.math.max

private const val MOD = 998244353
private const val INV2 = (MOD + 1) / 2
private const val EMPTY_KEY = Long.MIN_VALUE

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

private class LongIntHashMap(expectedSize: Int) {
    private val cap: Int
    private val mask: Int
    private val keys: LongArray
    private val vals: IntArray

    init {
        var c = 1
        val need = max(4, expectedSize * 2)
        while (c < need) c = c shl 1
        cap = c
        mask = cap - 1
        keys = LongArray(cap) { EMPTY_KEY }
        vals = IntArray(cap)
    }

    private fun hash(key: Long): Int {
        var x = key
        x = x xor (x ushr 33)
        x *= -0xae502812aa7333L
        x = x xor (x ushr 33)
        x *= -0x3b314601e57a13adL
        x = x xor (x ushr 33)
        return x.toInt()
    }

    fun get(key: Long): Int {
        var i = hash(key) and mask
        while (true) {
            val k = keys[i]
            if (k == EMPTY_KEY) return 0
            if (k == key) return vals[i]
            i = (i + 1) and mask
        }
    }

    fun add(key: Long, deltaMod: Int) {
        var i = hash(key) and mask
        while (true) {
            val k = keys[i]
            if (k == EMPTY_KEY) {
                keys[i] = key
                vals[i] = deltaMod
                return
            }
            if (k == key) {
                var v = vals[i] + deltaMod
                if (v >= MOD) v -= MOD
                vals[i] = v
                return
            }
            i = (i + 1) and mask
        }
    }
}

fun main() {
    val fs = FastScanner()
    val t = fs.nextInt()

    val MAXN = 200_000
    val pow2 = IntArray(MAXN + 1)
    val invPow2 = IntArray(MAXN + 1)
    pow2[0] = 1
    invPow2[0] = 1
    for (i in 1..MAXN) {
        pow2[i] = ((pow2[i - 1].toLong() * 2) % MOD).toInt()
        invPow2[i] = ((invPow2[i - 1].toLong() * INV2) % MOD).toInt()
    }

    val sb = StringBuilder()

    repeat(t) {
        val n = fs.nextInt()
        val a = LongArray(n)
        var z = 0
        for (i in 0 until n) {
            val v = fs.nextInt().toLong()
            a[i] = v
            if (v == 0L) z++
        }

        val base = pow2[z] // number of all-zero subsequences (including empty)
        var prefZero = 0
        var ans = 0L

        val map = LongIntHashMap(n)

        for (i in 0 until n) {
            val v = a[i]
            if (v == 0L) {
                prefZero++
            } else {
                val sumPow = map.get(v) // Σ 2^{zeros_before_i} over previous occurrences
                val contrib = (base.toLong() * invPow2[prefZero] % MOD) * sumPow % MOD
                ans += contrib
                if (ans >= MOD) ans -= MOD

                map.add(v, pow2[prefZero]) // current position can be the first of a future pair
            }
        }

        val res = (base + ans.toInt()) % MOD
        sb.append(res).append('\n')
    }

    print(sb.toString())
}