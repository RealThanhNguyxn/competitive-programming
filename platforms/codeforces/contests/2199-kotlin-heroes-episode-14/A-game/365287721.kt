import java.lang.StringBuilder
import kotlin.math.*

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

    fun nextInt(): Int {
        var c: Int
        do c = readByte() while (c <= 32)
        var sign = 1
        var x = 0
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
    val t = fs.nextInt()
    val out = StringBuilder()

    repeat(t) {
        val k = fs.nextInt()
        val a1 = fs.nextInt()
        val b1 = fs.nextInt()
        val a2 = fs.nextInt()
        val b2 = fs.nextInt()

        val sa = a1 + a2
        val sb = b1 + b2
        val wa = (if (a1 > b1) 1 else 0) + (if (a2 > b2) 1 else 0)

        var ok = false
        loop@ for (a3 in 0..k) {
            for (b3 in 0..k) {
                if (a3 == b3) continue

                val ta = sa + a3
                val tb = sb + b3
                val wA = wa + (if (a3 > b3) 1 else 0)
                val wB = 3 - wA

                if (tb > ta || (tb == ta && wB > wA)) {
                    ok = true
                    break@loop
                }
            }
        }

        out.append(if (ok) "YES\n" else "NO\n")
    }

    print(out.toString())
}