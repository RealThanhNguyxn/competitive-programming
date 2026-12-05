import java.io.*;
import java.util.*;

public class Main {
    static final long MOD = 998244353L;

    static long gcd(long x, long y) {
        while (y != 0) {
            long t = x % y;
            x = y;
            y = t;
        }
        return x;
    }

    static long modPow(long base, long exp, long mod) {
        long res = 1 % mod;
        base %= mod;
        while (exp > 0) {
            if ((exp & 1L) != 0) res = (res * base) % mod;
            base = (base * base) % mod;
            exp >>= 1;
        }
        return res;
    }

    static long eulerPhi(long n) {
        long res = n;
        for (long d = 2; d * d <= n; d++) {
            if (n % d == 0) {
                while (n % d == 0) n /= d;
                res -= res / d;
            }
        }
        if (n > 1) res -= res / n;
        return res;
    }

    static long order10(long n) {
        long e = eulerPhi(n);
        long tmp = e;
        List<Long> primes = new ArrayList<>();
        for (long d = 2; d * d <= tmp; d++) {
            if (tmp % d == 0) {
                primes.add(d);
                while (tmp % d == 0) tmp /= d;
            }
        }
        if (tmp > 1) primes.add(tmp);

        for (long p : primes) {
            while (e % p == 0 && modPow(10, e / p, n) == 1) {
                e /= p;
            }
        }
        return e;
    }

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        long aIn = Long.parseLong(st.nextToken());
        long bIn = Long.parseLong(st.nextToken());
        long k = Long.parseLong(st.nextToken());

        if (gcd(10L, aIn) > 1) {
            System.out.println(-1);
            return;
        }

        long a = order10(aIn);
        long m = k;

        if (gcd(10L, bIn) == 1) {
            long b = order10(bIn);
            long q = b / gcd(a, b);
            if (q == 1) {
                System.out.println(-1);
                return;
            }
            m = k + (k - 1) / (q - 1);
        }

        long d = m * a;
        long ans = (modPow(10, d, MOD) - 1 + MOD) % MOD;
        System.out.println(ans);
    }
}
