class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = s.size(), m = sub.size();
        bool ok[128][128] = {};
        for (int c = 0; c < 128; ++c) ok[c][c] = true;
        for (auto& e : mappings) ok[e[0]][e[1]] = true;

        for (int i = 0; i <= n - m; ++i) {
            int j = 0;
            while (j < m && ok[sub[j]][s[i + j]]) ++j;
            if (j == m) return true;
        }
        return false;
    }
};