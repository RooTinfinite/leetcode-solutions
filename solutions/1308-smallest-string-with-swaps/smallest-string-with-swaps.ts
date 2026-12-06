function smallestStringWithSwaps(s: string, pairs: number[][]): string {
    const n = s.length;
    const parent = Array.from({ length: n }, (_, i) => i);

    const find = (x: number): number => {
        if (parent[x] !== x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    };

    const union = (a: number, b: number): void => {
        parent[find(a)] = find(b);
    };

    for (const [a, b] of pairs) {
        union(a, b);
    }

    const groups = new Map<number, number[]>();

    for (let i = 0; i < n; i++) {
        const root = find(i);
        if (!groups.has(root)) groups.set(root, []);
        groups.get(root)!.push(i);
    }

    const ans = s.split("");

    for (const indices of groups.values()) {
        const chars = indices.map(i => s[i]).sort();
        indices.sort((a, b) => a - b);

        for (let i = 0; i < indices.length; i++) {
            ans[indices[i]] = chars[i];
        }
    }

    return ans.join("");
}