import java.lang.StringBuilder
import kotlin.math.abs
import kotlin.math.max
import kotlin.math.min

private class FastScanner {
    private val data = ByteArray(1 shl 16)
    private var len = 0
    private var ptr = 0
    private fun readByte(): Int {
        if (ptr >= len) {
            len = System.`in`.read(data)
            ptr = 0
            if (len <= 0) return -1
        }
        return data[ptr++].toInt()
    }
    fun nextLong(): Long {
        var c: Int
        do c = readByte() while (c <= 32)
        var sign = 1
        var x = 0L
        var ch = c
        if (ch == '-'.code) {
            sign = -1
            ch = readByte()
        }
        while (ch > 32 && ch >= 0) {
            x = x * 10 + (ch - '0'.code)
            ch = readByte()
        }
        return x * sign
    }
}

fun main() {
    val fs = FastScanner()
    val t = fs.nextLong().toInt()
    val out = StringBuilder()

    repeat(t) {
        val a = fs.nextLong()
        val b = fs.nextLong()
        val c = fs.nextLong()
        val d = fs.nextLong()

        val mx = max(a, b)
        val mn = min(c, d)

        val ans = if (mx > mn) {
            (c - a) + (d - b)
        } else {
            abs(a - b) + (c + d - mn - mx)
        }
        out.append(ans).append('\n')
    }
    print(out.toString())
}