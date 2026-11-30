class Solution {
public:
    unordered_map<int, vector<int>> adj;
    int solve(int node, vector<int>& op, vector<int>& score) {
        if(adj[node].size() == 0) {
            return score[node];
        }

        int minScore = INT_MAX;
        int sum = 0;
        for(auto& it : adj[node]) {
            int sc = solve(it, op, score);
            minScore = min(minScore, sc);
            sum += sc;
        }
        if(minScore < 0) {
            sum += abs(minScore);
            return sum + score[node];
        }
        if(op[node] == 1) {
            return sum - minScore + score[node];
        }
        return sum + score[node];
    }
    int maxScore(vector<int>& parent, vector<int>& op, vector<int>& score) {
        int n = parent.size();
        for(int i = 0; i < n; i++) {
            adj[parent[i]].push_back(i);
        }

        return solve(0, op, score);
    }
};