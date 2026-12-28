int minLights(int* lights, int lightsSize) {
    int n = lightsSize;
    int* diff = calloc((size_t)n + 1, sizeof(*diff));
    if (diff == NULL) {
        return 0;
    }

    for (int i = 0; i < n; i++) {
        int v = lights[i];
        if (v > 0) {
            int l = i - v > 0 ? i - v : 0;
            int r = i + v + 1 < n ? i + v + 1 : n;
            diff[l] += 1;
            diff[r] -= 1;
        }
    }
    diff[n] += 1;

    int isLit = 0, len = 0;
    int ans = 0;
    for (int i = 0; i <= n; i++) {
        isLit += diff[i];

        if (isLit > 0) {
            ans += (len + 2) / 3;
            len = 0;
        } else {
            len++;
        }
    }

    free(diff);
    return ans;
}