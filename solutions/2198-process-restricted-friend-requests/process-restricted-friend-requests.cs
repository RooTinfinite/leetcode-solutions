public class Solution {
    public bool[] FriendRequests(int n, int[][] restrictions,
                                 int[][] requests) {
        UnionFind uf = new UnionFind(n);
        bool[] ans = new bool[requests.Length];

        for (int i = 0; i < requests.Length; i++) {
            int[] req = requests[i];
            int x = uf.Findset(req[0]), y = uf.Findset(req[1]);
            if (x != y) {
                bool check = true;
                foreach (int[] res in restrictions) {
                    int u = uf.Findset(res[0]), v = uf.Findset(res[1]);
                    if ((x == u && y == v) || (x == v && y == u)) {
                        check = false;
                        break;
                    }
                }
                if (check) {
                    ans[i] = true;
                    uf.Unite(x, y);
                } else {
                    ans[i] = false;
                }
            } else {
                ans[i] = true;
            }
        }
        return ans;
    }

    // Union-find template
    public class UnionFind {
        private int[] parent;
        private int[] size;
        private int n;
        // Current number of connected components
        public int SetCount { get; private set; }

        public UnionFind(int _n) {
            n = _n;
            SetCount = _n;
            parent = new int[n];
            size = new int[n];
            for (int i = 0; i < n; i++) {
                parent[i] = i;
                size[i] = 1;
            }
        }

        public int Findset(int x) {
            if (parent[x] != x) {
                parent[x] = Findset(parent[x]);
            }
            return parent[x];
        }

        public bool Unite(int x, int y) {
            x = Findset(x);
            y = Findset(y);
            if (x == y) {
                return false;
            }
            if (size[x] < size[y]) {
                int temp = x;
                x = y;
                y = temp;
            }
            parent[y] = x;
            size[x] += size[y];
            SetCount--;
            return true;
        }

        public bool Connected(int x, int y) {
            x = Findset(x);
            y = Findset(y);
            return x == y;
        }
    }
}