class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        if (n > (int)t.size()) return false;

        int dp0 = 0, dp1 = 0;
        for (char c : t) {
            dp1 = max(dp1 + (s[dp1] == c), dp0 + 1);
            if (s[dp0] == c) dp0++;
            if (dp1 == n) return true;
        }
        return false;
    }
};