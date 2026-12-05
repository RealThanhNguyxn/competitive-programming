import java.io.BufferedInputStream
import kotlin.math.abs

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

    fun nextLong(): Long {
        var c: Int
        do c = readByte() while (c <= 32)
        var sgn = 1
        if (c == '-'.code) { sgn = -1; c = readByte() }
        var x = 0L
        while (c > 32) {
            x = x * 10 + (c - '0'.code)
            c = readByte()
        }
        return if (sgn == 1) x else -x
    }
}

private fun upperBound(a: LongArray, x: Long): Int {
    var l = 0
    var r = a.size
    while (l < r) {
        val mid = (l + r) ushr 1
        if (a[mid] <= x) l = mid + 1 else r = mid
    }
    return l
}

fun main() {
    val fs = FastScanner()
    val n = fs.nextInt()
    val q = fs.nextInt()

    val a = LongArray(n)
    for (i in 0 until n) a[i] = fs.nextLong()

    // pos[i] = position (1-indexed) in minimal b where the i-th a[i] is matched (using the forced endpoint mapping)
    val pos = LongArray(n)
    pos[0] = 1L

    val step = LongArray(n - 1) // step[i] between a[i] -> a[i+1]
    for (i in 0 until n - 1) {
        val s = if (a[i] == a[i + 1]) 2L else abs(a[i + 1] - a[i])
        step[i] = s
        pos[i + 1] = pos[i] + s
    }

    val m = pos[n - 1] // minimal length of b

    val out = StringBuilder()
    for (qq in 0 until q) {
        val x = fs.nextLong()
        val ans: Long = if (x > m) {
            -1L
        } else {
            var idx = upperBound(pos, x) - 1
            if (idx < 0) idx = 0
            if (idx == n - 1) {
                a[n - 1]
            } else {
                val off = x - pos[idx] // 0..step[idx]
                if (a[idx] == a[idx + 1]) {
                    if (off == 1L) 0L else a[idx]
                } else {
                    val dir = if (a[idx + 1] > a[idx]) 1L else -1L
                    a[idx] + dir * off
                }
            }
        }

        if (qq > 0) out.append(' ')
        out.append(ans)
    }
    print(out.toString())
}