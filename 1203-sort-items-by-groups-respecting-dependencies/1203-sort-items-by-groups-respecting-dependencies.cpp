
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemGraph(n), groupGraph(m);
        vector<int> itemDegree(n, 0), groupDegree(m, 0);

        for (int i = 0; i < n; ++i) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                ++itemDegree[i];

                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    ++groupDegree[group[i]];
                }
            }
        }

        auto topoSort = [](const vector<vector<int>>& graph,
                           vector<int> degree) {
            queue<int> q;
            vector<int> order;

            for (int i = 0; i < (int)degree.size(); ++i) {
                if (degree[i] == 0) {
                    q.push(i);
                }
            }

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);

                for (int v : graph[u]) {
                    if (--degree[v] == 0) {
                        q.push(v);
                    }
                }
            }

            return order;
        };

        vector<int> groupOrder = topoSort(groupGraph, groupDegree);
        vector<int> itemOrder = topoSort(itemGraph, itemDegree);

        if ((int)groupOrder.size() != m ||
            (int)itemOrder.size() != n) {
            return {};
        }

        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);

        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                result.push_back(item);
            }
        }

        return result;
    }
};
