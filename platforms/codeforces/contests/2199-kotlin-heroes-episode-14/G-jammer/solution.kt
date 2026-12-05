import java.io.BufferedInputStream
import kotlin.math.sqrt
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

    fun nextLong(): Long {
        var c: Int
        do c = readByte() while (c <= 32)
        var sgn = 1
        if (c == '-'.code) {
            sgn = -1
            c = readByte()
        }
        var x = 0L
        while (c > 32) {
            x = x * 10 + (c - '0'.code)
            c = readByte()
        }
        return if (sgn == 1) x else -x
    }
}

private fun isqrt(x: Long): Long {
    if (x <= 0L) return 0L
    var r = sqrt(x.toDouble()).toLong()
    while ((r + 1) > 0 && (r + 1) * (r + 1) <= x) r++
    while (r * r > x) r--
    return r
}

fun main() {
    val fs = FastScanner()
    val t = fs.nextLong().toInt()
    val out = StringBuilder()

    repeat(t) {
        var n = fs.nextLong()
        var m = fs.nextLong()
        val r = fs.nextLong()

        // iterate over smaller dimension
        if (n > m) {
            val tmp = n; n = m; m = tmp
        }

        val r2 = r * r
        var ans = 0L

        // temporary arrays for segments (at most 3)
        val L = LongArray(3)
        val H = LongArray(3)

        var x = 0L
        while (x <= n) {
            var segCnt = 0

            val touchLR = (n <= 2L * r) && (x >= n - r) && (x <= r)
            if (touchLR) {
                L[0] = 0L
                H[0] = m
                segCnt = 1
            } else {
                if (x <= r) {
                    L[segCnt] = 0L
                    H[segCnt] = min(m, r)
                    segCnt++
                }
                if (x >= n - r) {
                    L[segCnt] = max(0L, m - r)
                    H[segCnt] = m
                    segCnt++
                }
                if (m <= 2L * r) {
                    L[segCnt] = max(0L, m - r)
                    H[segCnt] = min(m, r)
                    segCnt++
                }
            }

            if (segCnt == 0) {
                x++
                continue
            }

            // sort segments by L (segCnt <= 3) - simple sort
            for (i in 0 until segCnt) {
                var best = i
                for (j in i + 1 until segCnt) if (L[j] < L[best]) best = j
                if (best != i) {
                    val tl = L[i]; L[i] = L[best]; L[best] = tl
                    val th = H[i]; H[i] = H[best]; H[best] = th
                }
            }

            // merge segments into first few positions
            var mCnt = 0
            var curL = L[0]
            var curH = H[0]
            for (i in 1 until segCnt) {
                val nl = L[i]
                val nh = H[i]
                if (nl > curH + 1) {
                    L[mCnt] = curL
                    H[mCnt] = curH
                    mCnt++
                    curL = nl
                    curH = nh
                } else {
                    if (nh > curH) curH = nh
                }
            }
            L[mCnt] = curL
            H[mCnt] = curH
            mCnt++

            // exclude too close to (0,0): x^2 + y^2 > r^2  => y >= floor(sqrt(r^2 - x^2)) + 1
            var lo = 0L
            if (x <= r) {
                val rem = r2 - x * x
                lo = isqrt(rem) + 1
            }

            // exclude too close to (n,m): (n-x)^2 + (m-y)^2 > r^2 => y <= m - (floor(sqrt(r^2 - (n-x)^2)) + 1)
            var hi = m
            val dx = n - x
            if (dx <= r) {
                val rem = r2 - dx * dx
                hi = m - (isqrt(rem) + 1)
            }

            if (lo <= hi) {
                for (i in 0 until mCnt) {
                    val a = max(L[i], lo)
                    val b = min(H[i], hi)
                    if (a <= b) ans += (b - a + 1)
                }
            }

            x++
        }

        out.append(ans).append('\n')
    }

    print(out.toString())
}