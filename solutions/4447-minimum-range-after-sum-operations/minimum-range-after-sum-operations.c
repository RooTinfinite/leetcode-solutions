static long long max3(long long x, long long y, long long z) {
    long long m = x;
    if (y > m) m = y;
    if (z > m) m = z;
    return m;
}

static long long min3(long long x, long long y, long long z) {
    long long m = x;
    if (y < m) m = y;
    if (z < m) m = z;
    return m;
}

int minRange(int a, int b, int c) {
    long long (*s)[3] = (long long (*)[3])malloc(sizeof(long long[3]));
    int sSize = 1;
    s[0][0] = a;
    s[0][1] = b;
    s[0][2] = c;

    long long r = max3((long long)a, (long long)b, (long long)c) -
                  min3((long long)a, (long long)b, (long long)c);

    for (int i = 0; i < 4; ++i) {
        int nextCap = sSize * 3;
        long long (*nxt)[3] = (long long (*)[3])malloc((size_t)nextCap * sizeof(long long[3]));
        int nextSize = 0;

        for (int j = 0; j < sSize; ++j) {
            long long x0 = s[j][0], x1 = s[j][1], x2 = s[j][2];
            long long m[3][3] = {
                {x1 + x2, x1, x2},
                {x0, x0 + x2, x2},
                {x0 + x1, x0, x1}
            };

            for (int k = 0; k < 3; ++k) {
                long long u = max3(m[k][0], m[k][1], m[k][2]);
                long long v = min3(m[k][0], m[k][1], m[k][2]);
                long long diff = u - v;
                if (diff < r) {
                    r = diff;
                }
                nxt[nextSize][0] = m[k][0];
                nxt[nextSize][1] = m[k][1];
                nxt[nextSize][2] = m[k][2];
                nextSize++;
            }
        }

        free(s);
        s = nxt;
        sSize = nextSize;
    }

    free(s);
    return (int)r;
}