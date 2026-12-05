import java.io.*;

public class Main {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        int[][] a = new int[n][n];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                a[i][j] = fs.nextInt();
            }
        }

        int[][] dist = new int[n][n];
        int[] q = new int[n * n];
        int head = 0, tail = 0;

        dist[0][0] = 1;
        q[tail++] = 0;

        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};

        while (head < tail) {
            int cur = q[head++];
            int r = cur / n;
            int c = cur % n;

            if (r == n - 1 && c == n - 1) {
                System.out.println(dist[r][c]);
                return;
            }

            boolean needSmaller = ((r + c) & 1) == 0;
            int nextDist = dist[r][c] + 1;

            for (int k = 0; k < 4; k++) {
                int nr = r + dr[k];
                int nc = c + dc[k];
                if (nr < 0 || nr >= n || nc < 0 || nc >= n || dist[nr][nc] != 0) {
                    continue;
                }
                if (needSmaller ? (a[nr][nc] < a[r][c]) : (a[nr][nc] > a[r][c])) {
                    dist[nr][nc] = nextDist;
                    q[tail++] = nr * n + nc;
                }
            }
        }

        System.out.println(-1);
    }

    static class FastScanner {
        private final InputStream in;
        private final byte[] buffer = new byte[1 << 16];
        private int ptr = 0, len = 0;

        FastScanner(InputStream in) {
            this.in = in;
        }

        private int readByte() throws IOException {
            if (ptr >= len) {
                len = in.read(buffer);
                ptr = 0;
                if (len <= 0) return -1;
            }
            return buffer[ptr++];
        }

        int nextInt() throws IOException {
            int c = readByte();
            while (c <= ' ') {
                if (c == -1) return -1;
                c = readByte();
            }
            int val = 0;
            while (c > ' ') {
                val = val * 10 + (c - '0');
                c = readByte();
            }
            return val;
        }
    }
}
