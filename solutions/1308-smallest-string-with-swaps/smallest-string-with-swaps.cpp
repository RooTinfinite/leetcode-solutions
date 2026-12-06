// union find class with size
constexpr int N=1e5;
int Root[N], Size[N];
class UnionFind {
public:
    int n;
    UnionFind(int n): n(n){
        iota(Root, Root+n, 0); 
        fill_n(Size, n, 1);   
    }
    
    int Find(int x) { //path compressed
        return (x==Root[x]) ? x : Root[x] = Find(Root[x]);
    }

    bool Union(int x, int y) {       
        x=Find(x), y=Find(y);
        if (x == y) return 0; //already have same root
        if (Size[x] > Size[y]) {
            Size[x] +=Size[y];
            Root[y] = x;
        } 
        else {
            Size[y] += Size[x];
            Root[x] = y;
        }       
        return 1;// merge 2 disjoint sets
    } 
};
bitset<N> isRt;
string seq[N];
vector<int> idx[N];
class Solution {
public:
    static string smallestStringWithSwaps(string& s, vector<vector<int>>& pairs) {
        const int n=s.size();
        UnionFind G(n);
        for(auto& p : pairs)
            G.Union(p[0], p[1]);

        memset(&isRt, 0, (n+7)>>3);//reset isRt
        for(int i=0; i<n; i++){
            int Rt=G.Find(i);
            if(!isRt[Rt]){ 
                const int sz=Size[Rt];
                seq[Rt]="";// reset
                idx[Rt].clear();
                
                seq[Rt].reserve(sz); 
                idx[Rt].reserve(sz);
                isRt[Rt]=1;
            }
            seq[Rt].push_back(s[i]);
            idx[Rt].push_back(i);
        }
        for(int rt=isRt._Find_first(); rt<n; rt=isRt._Find_next(rt)){
            sort(seq[rt].begin(), seq[rt].end());
            const int jM=idx[rt].size();
            for (int j=0; j<jM; j++) 
                s[idx[rt][j]]=seq[rt][j];
        }
        return s;
    }
};