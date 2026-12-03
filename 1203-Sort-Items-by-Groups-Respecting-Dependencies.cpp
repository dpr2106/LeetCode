
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // 1. Give every ungrouped item its own group
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Store items belonging to each group
        vector<vector<int>> groupItems(m);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        // 2. Build two graphs
        vector<vector<int>> groupGraph(m);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        for (int v = 0; v < n; v++) {

            for (int u : beforeItems[v]) {

                // Dependency within the same group
                if (group[u] == group[v]) {
                    itemGraph[u].push_back(v);
                    itemIndegree[v]++;
                }

                // Dependency between different groups
                else {
                    groupGraph[group[u]].push_back(group[v]);
                    groupIndegree[group[v]]++;
                }
            }
        }

        // 3. Topologically sort groups
        queue<int> q;

        for (int i = 0; i < m; i++) {
            if (groupIndegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> groupOrder;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            groupOrder.push_back(u);

            for (int v : groupGraph[u]) {
                groupIndegree[v]--;

                if (groupIndegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        // A cycle exists in the group graph
        if (groupOrder.size() != m) {
            return {};
        }

        // 4. Topologically sort items inside each group
        vector<int> ans;

        for (int g : groupOrder) {

            for (int item : groupItems[g]) {
                if (itemIndegree[item] == 0) {
                    q.push(item);
                }
            }

            int processed = 0;

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                ans.push_back(u);
                processed++;

                for (int v : itemGraph[u]) {
                    itemIndegree[v]--;

                    if (itemIndegree[v] == 0) {
                        q.push(v);
                    }
                }
            }

            // A cycle exists inside this group
            if (processed != groupItems[g].size()) {
                return {};
            }
        }

        return ans;
    }
};
