class DSU {
    constructor(n) {
        this.parent = Array.from({length: n}, (_, i) => i);
        this.rank = Array(n).fill(0);
    }

    find(x) {
        const parent = this.parent;
        while (parent[x] !== x) x = parent[x] = parent[parent[x]];
        return x;
    }

    union(x, y) {
        [x, y] = [this.find(x), this.find(y)];
        if (x === y) return;
        if (this.rank[x] < this.rank[y]) [x, y] = [y, x];
        this.parent[y] = x;  // lower tree goes under the higher one
        if (this.rank[x] === this.rank[y]) this.rank[x]++;
    }
}

var smallestStringWithSwaps = function(s, pairs) {
    const dsu = new DSU(s.length);
    for (const [x, y] of pairs) dsu.union(x, y);

    const root = Array.from(s, (_, i) => dsu.find(i));  // root[i]: the root of i's group
    const letters = new Map();  // letters[root]: the letters of its group
    root.forEach((r, i) => letters.has(r) ? letters.get(r).push(s[i]) : letters.set(r, [s[i]]));
    for (const chars of letters.values()) chars.sort().reverse();  // the smallest letter ends on top
    return root.map(r => letters.get(r).pop()).join('');
};