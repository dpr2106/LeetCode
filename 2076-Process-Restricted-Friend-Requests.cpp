
class Solution {
public:

    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {

        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> result;

        for (auto &req : requests) {

            int u = req[0];
            int v = req[1];

            int pu = find(u);
            int pv = find(v);

            // Already in the same component
            if (pu == pv) {
                result.push_back(true);
                continue;
            }

            bool valid = true;

            // Check all restrictions
            for (auto &r : restrictions) {

                int px = find(r[0]);
                int py = find(r[1]);

                if ((px == pu && py == pv) ||
                    (px == pv && py == pu)) {

                    valid = false;
                    break;
                }
            }

            if (valid) {
                unite(pu, pv);
                result.push_back(true);
            }
            else {
                result.push_back(false);
            }
        }

        return result;
    }
};
