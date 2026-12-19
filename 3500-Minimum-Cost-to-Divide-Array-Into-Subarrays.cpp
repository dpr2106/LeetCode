class Solution {
public:
    using ll = long long;

    struct Line {
        ll m, b;

        ll get(ll x) {
            return m * x + b;
        }
    };

    bool bad(Line a, Line b, Line c) {
        return (__int128)(b.b - a.b) * (b.m - c.m) >=
               (__int128)(c.b - b.b) * (a.m - b.m);
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> s(n + 1, 0), c(n + 1, 0);

        for (int i = 0; i < n; i++) {
            s[i + 1] = s[i] + nums[i];
            c[i + 1] = c[i] + cost[i];
        }

        const ll INF = LLONG_MAX / 4;

        vector<ll> prev(n + 1, INF), curr(n + 1, INF);
        prev[0] = 0;

        ll ans = INF;

        for (int t = 1; t <= n; t++) {
            fill(curr.begin(), curr.end(), INF);

            deque<Line> dq;

            auto add = [&](ll m, ll b) {
                Line nw = {m, b};

                while (dq.size() >= 2 &&
                       bad(dq[dq.size() - 2], dq.back(), nw)) {
                    dq.pop_back();
                }

                dq.push_back(nw);
            };

            if (prev[t - 1] != INF) {
                add(-c[t - 1], prev[t - 1]);
            }

            for (int i = t; i <= n; i++) {
                ll x = s[i] + 1LL * k * t;

                while (dq.size() >= 2 &&
                       dq[1].get(x) <= dq[0].get(x)) {
                    dq.pop_front();
                }

                if (!dq.empty()) {
                    curr[i] = x * c[i] + dq.front().get(x);
                }

                if (i < n && prev[i] != INF) {
                    add(-c[i], prev[i]);
                }
            }

            ans = min(ans, curr[n]);
            prev.swap(curr);
        }

        return ans;
    }
};