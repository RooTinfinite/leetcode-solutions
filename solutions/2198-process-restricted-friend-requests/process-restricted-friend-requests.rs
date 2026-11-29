use std::collections::HashMap;

// Union-find template
struct UnionFind {
    parent: Vec<usize>,
    size: Vec<usize>,
    n: usize,
    // Current number of connected components
    setCount: usize,
}

impl UnionFind {
    fn new(n: usize) -> Self {
        let mut parent = vec![0; n];
        for i in 0..n {
            parent[i] = i;
        }
        UnionFind {
            parent,
            size: vec![1; n],
            n,
            setCount: n,
        }
    }

    fn findset(&mut self, x: usize) -> usize {
        if self.parent[x] != x {
            self.parent[x] = self.findset(self.parent[x]);
        }
        self.parent[x]
    }

    fn unite(&mut self, x: usize, y: usize) -> bool {
        let mut x = self.findset(x);
        let mut y = self.findset(y);
        if x == y {
            return false;
        }
        if self.size[x] < self.size[y] {
            std::mem::swap(&mut x, &mut y);
        }
        self.parent[y] = x;
        self.size[x] += self.size[y];
        self.setCount -= 1;
        true
    }

    fn connected(&mut self, x: usize, y: usize) -> bool {
        let x = self.findset(x);
        let y = self.findset(y);
        x == y
    }
}

impl Solution {
    pub fn friend_requests(n: i32, restrictions: Vec<Vec<i32>>, requests: Vec<Vec<i32>>) -> Vec<bool> {
        let n = n as usize;
        let mut uf = UnionFind::new(n);
        let mut ans = Vec::new();

        for req in requests {
            let x = uf.findset(req[0] as usize);
            let y = uf.findset(req[1] as usize);
            if x != y {
                let mut check = true;
                for res in &restrictions {
                    let u = uf.findset(res[0] as usize);
                    let v = uf.findset(res[1] as usize);
                    if (x == u && y == v) || (x == v && y == u) {
                        check = false;
                        break;
                    }
                }
                if check {
                    ans.push(true);
                    uf.unite(x, y);
                } else {
                    ans.push(false);
                }
            } else {
                ans.push(true);
            }
        }
        ans
    }
}