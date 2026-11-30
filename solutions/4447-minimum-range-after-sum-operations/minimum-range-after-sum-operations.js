var minRange = function(a, b, c) {
    let s = [[a, b, c]];
    let r = Math.max(a, b, c) - Math.min(a, b, c);

    for (let i = 0; i < 4; ++i) {
        const nxt = [];
        for (const x of s) {
            const m = [
                [x[1] + x[2], x[1], x[2]],
                [x[0], x[0] + x[2], x[2]],
                [x[0] + x[1], x[0], x[1]]
            ];

            for (const y of m) {
                const u = Math.max(y[0], y[1], y[2]);
                const v = Math.min(y[0], y[1], y[2]);
                r = Math.min(r, u - v);
                nxt.push(y);
            }
        }
        s = nxt;
    }

    return r;
};