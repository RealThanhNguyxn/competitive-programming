import java.io.*;
import java.math.BigInteger;
import java.util.*;

public class Solution {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        BigInteger t1 = new BigInteger(sc.next());
        BigInteger t2 = new BigInteger(sc.next());
        int n = sc.nextInt();

        if (n == 1) {
            System.out.println(t1);
            return;
        }
        if (n == 2) {
            System.out.println(t2);
            return;
        }

        BigInteger a = t1, b = t2;
        for (int i = 3; i <= n; i++) {
            BigInteger c = a.add(b.multiply(b));
            a = b;
            b = c;
        }

        System.out.println(b);
    }
}
