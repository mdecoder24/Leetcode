class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& queries) {
        int n = s.size();
        vector<int> first(26, -1), last(26, -1);
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            if (first[c] == -1) first[c] = i;
            last[c] = i;
        }

        vector<vector<int>> memo(26, vector<int>(26, -2));

        auto solve = [&](int c, int d) -> int {
            vector<int> cand = {0};
            for (int ch = c; ch <= d; ch++) {
                if (first[ch] == -1) continue;
                if (first[ch] <= n - 2) cand.push_back(first[ch]);
                if (last[ch]  <= n - 2) cand.push_back(last[ch]);
            }
            sort(cand.begin(), cand.end());

            for (int i : cand) {
                int L = 0, R = 0;
                for (int ch = c; ch <= d; ch++) {
                    if (first[ch] == -1) continue;
                    if (first[ch] <= i) L++;
                    if (last[ch] > i)   R++;
                }
                if (L == R) return i;
            }
            return -1;
        };

        vector<int> ans;
        ans.reserve(queries.size());
        for (auto& q : queries) {
            int c = q[0] - 'a', d = q[1] - 'a';
            if (memo[c][d] == -2) memo[c][d] = solve(c, d);
            ans.push_back(memo[c][d]);
        }
        return ans;
    }
};