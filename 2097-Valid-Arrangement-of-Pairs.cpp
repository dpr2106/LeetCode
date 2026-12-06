class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> indegree, outdegree;

        // Build directed graph
        for (auto &p : pairs) {
            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);
            outdegree[u]++;
            indegree[v]++;
        }

        // Find starting vertex
        int start = pairs[0][0];

        for (auto &[node, degree] : outdegree) {
            if (degree - indegree[node] == 1) {
                start = node;
                break;
            }
        }

        // Hierholzer's algorithm
        stack<int> st;
        vector<int> path;

        st.push(start);

        while (!st.empty()) {
            int u = st.top();

            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                st.push(v);
            } 
            else {
                path.push_back(u);
                st.pop();
            }
        }

        // Reverse the Eulerian path
        reverse(path.begin(), path.end());

        // Convert vertices into edges
        vector<vector<int>> ans;

        for (int i = 1; i < path.size(); i++) {
            ans.push_back({path[i - 1], path[i]});
        }

        return ans;
    }
};