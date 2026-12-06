function sortItems(n: number, m: number, group: number[], beforeItems: number[][]): number[] {
    const toposort = (before: number[][]): number[] => {  // before[v]: everything that must come before v
        const after: number[][] = before.map(() => []);  // after[u]: everything that waits for u
        before.forEach((earlier, v) => earlier.forEach(u => after[u].push(v)));
        const need = before.map(earlier => earlier.length);  // need[v]: how many v still waits for
        const ready = [...need.keys()].filter(v => !need[v]);
        for (const u of ready)  // the list grows while we walk it
            for (const v of after[u])
                if (!--need[v])
                    ready.push(v);
        return ready.length === before.length ? ready : [];  // a cycle leaves somebody waiting
    };

    group = group.map((g, i) => g >= 0 ? g : m + i);  // an item without a group is its own group
    const beforeGroups: number[][] = Array.from({length: m + n}, () => []);  // the groups that must come before each group
    group.forEach((g, i) => {
        for (const j of beforeItems[i])
            if (group[j] !== g)
                beforeGroups[g].push(group[j]);
    });

    const items = toposort(beforeItems), groups = toposort(beforeGroups);
    if (!items.length || !groups.length)
        return [];
    const rank: number[] = new Array(m + n);
    groups.forEach((g, r) => rank[g] = r);
    return items.sort((i, j) => rank[group[i]] - rank[group[j]]);  // stable: the items of a group keep their order
}