func sortItems(n int, m int, group []int, beforeItems [][]int) []int {
    for i, g := range group {
        if g < 0 {
            group[i] = m + i  // an item without a group is its own group
        }
    }
    beforeGroups := make([][]int, m+n)  // the groups that must come before each group
    for i, g := range group {
        for _, j := range beforeItems[i] {
            if group[j] != g {
                beforeGroups[g] = append(beforeGroups[g], group[j])
            }
        }
    }

    items, groups := toposort(beforeItems), toposort(beforeGroups)
    if items == nil || groups == nil {
        return []int{}
    }
    rank := make([]int, m+n)
    for r, g := range groups {
        rank[g] = r
    }
    slices.SortStableFunc(items, func(i, j int) int {  // stable: the items of a group keep their order
        return rank[group[i]] - rank[group[j]]
    })
    return items
}

func toposort(before [][]int) []int {  // before[v]: everything that must come before v
    after := make([][]int, len(before))  // after[u]: everything that waits for u
    need := make([]int, len(before))  // need[v]: how many v still waits for
    ready := []int{}
    for v, earlier := range before {
        need[v] = len(earlier)
        for _, u := range earlier {
            after[u] = append(after[u], v)
        }
        if need[v] == 0 {
            ready = append(ready, v)
        }
    }
    for k := 0; k < len(ready); k++ {  // the list grows while we walk it
        for _, v := range after[ready[k]] {
            need[v]--
            if need[v] == 0 {
                ready = append(ready, v)
            }
        }
    }
    if len(ready) < len(before) {
        return nil  // a cycle leaves somebody waiting
    }
    return ready
}