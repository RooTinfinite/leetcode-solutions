// Union-find template
class UnionFind {
    constructor(n) {
        this.n = n;
        // Current number of connected components
        this.setCount = n;
        this.parent = Array.from({ length: n }, (_, i) => i);
        this.size = new Array(n).fill(1);
    }

    findset(x) {
        if (this.parent[x] !== x) {
            this.parent[x] = this.findset(this.parent[x]);
        }
        return this.parent[x];
    }

    unite(x, y) {
        x = this.findset(x);
        y = this.findset(y);
        if (x === y) {
            return false;
        }
        if (this.size[x] < this.size[y]) {
            [x, y] = [y, x];
        }
        this.parent[y] = x;
        this.size[x] += this.size[y];
        this.setCount--;
        return true;
    }

    connected(x, y) {
        x = this.findset(x);
        y = this.findset(y);
        return x === y;
    }
}

var friendRequests = function (n, restrictions, requests) {
    const uf = new UnionFind(n);
    const ans = [];
    for (const req of requests) {
        const x = uf.findset(req[0]),
            y = uf.findset(req[1]);
        if (x !== y) {
            let check = true;
            for (const res of restrictions) {
                const u = uf.findset(res[0]),
                    v = uf.findset(res[1]);
                if ((x === u && y === v) || (x === v && y === u)) {
                    check = false;
                    break;
                }
            }
            if (check) {
                ans.push(true);
                uf.unite(x, y);
            } else {
                ans.push(false);
            }
        } else {
            ans.push(true);
        }
    }
    return ans;
};