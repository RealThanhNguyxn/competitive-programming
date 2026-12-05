import java.lang.StringBuilder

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

        if (k == 1) {
            out.append("YES\n")
            out.append("1\n")
            out.append("*\n")
            out.append(".\n")
            return@repeat
        }

        val mod = k % 5
        if (mod == 2 || mod == 4) {
            out.append("NO\n")
            return@repeat
        }

        out.append("YES\n")

        var n: Int
        lateinit var r0: CharArray
        lateinit var r1: CharArray

        if (mod == 0) {
            val x = k / 5
            n = 3 * x
            r0 = CharArray(n) { '.' }
            r1 = CharArray(n) { '.' }
            for (i in 0 until x) r0[3 * i + 1] = '*'
        } else if (mod == 3) {
            val x = (k - 3) / 5
            n = 3 * x + 2
            r0 = CharArray(n) { '.' }
            r1 = CharArray(n) { '.' }
            for (i in 0..x) r0[3 * i + 1] = '*'
        } else { // mod == 1 and k >= 6
            val x = (k - 6) / 5
            n = 3 * x + 4
            r0 = CharArray(n) { '.' }
            r1 = CharArray(n) { '.' }
            r0[0] = '*'
            r0[n - 1] = '*'
            for (i in 1..x) r0[3 * i] = '*'
        }

        out.append(n).append('\n')
        out.append(r0.concatToString()).append('\n')
        out.append(r1.concatToString()).append('\n')
    }

    print(out.toString())
}