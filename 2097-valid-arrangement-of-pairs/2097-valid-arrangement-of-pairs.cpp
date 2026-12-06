
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> degree;

        for (const auto& p : pairs) {
            graph[p[0]].push_back(p[1]);
            degree[p[0]]++;
            degree[p[1]]--;
        }

        int start = pairs[0][0];

        for (const auto& [node, diff] : degree) {
            if (diff == 1) {
                start = node;
                break;
            }
        }

        vector<int> path, st;
        st.push_back(start);

        while (!st.empty()) {
            int node = st.back();

            if (!graph[node].empty()) {
                int next = graph[node].back();
                graph[node].pop_back();
                st.push_back(next);
            } else {
                path.push_back(node);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> result;
        result.reserve(pairs.size());

        for (int i = 1; i < path.size(); ++i) {
            result.push_back({path[i - 1], path[i]});
        }

        return result;
    }
};
