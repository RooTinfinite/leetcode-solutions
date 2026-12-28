function minLights(lights: number[]): number {
    const n = lights.length;
    const diff = Array.from({ length: n + 1 }, () => 0);

    for (let i = 0; i < n; i++) {
        const v = lights[i];
        if (v > 0) {
            diff[Math.max(0, i - v)] += 1;
            diff[Math.min(n, i + v + 1)] -= 1;
        }
    }
    diff[n] += 1;

    let isLit = 0,
        len = 0;
    let ans = 0;
    for (let i = 0; i <= n; i++) {
        isLit += diff[i];

        if (isLit > 0) {
            ans += Math.ceil(len / 3);
            len = 0;
        } else {
            len++;
        }
    }

    return ans;
}