class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        vector<vector<unordered_set<int>>> seen(
            n + 1, vector<unordered_set<int>>(m + 1)
        );

        function<bool(int, int, int)> dfs = [&](int i, int j, int d) {
            if (i == n && j == m)
                return d == 0;

            if (!seen[i][j].insert(d).second)
                return false;

            if (i < n && isdigit(s1[i])) {
                int num = 0;
                for (int k = i; k < n && isdigit(s1[k]); ++k) {
                    num = num * 10 + s1[k] - '0';
                    if (dfs(k + 1, j, d + num))
                        return true;
                }
            }

            if (j < m && isdigit(s2[j])) {
                int num = 0;
                for (int k = j; k < m && isdigit(s2[k]); ++k) {
                    num = num * 10 + s2[k] - '0';
                    if (dfs(i, k + 1, d - num))
                        return true;
                }
            }

            if (d > 0 && j < m && isalpha(s2[j]))
                if (dfs(i, j + 1, d - 1))
                    return true;

            if (d < 0 && i < n && isalpha(s1[i]))
                if (dfs(i + 1, j, d + 1))
                    return true;

            if (d == 0 && i < n && j < m &&
                isalpha(s1[i]) && s1[i] == s2[j])
                if (dfs(i + 1, j + 1, 0))
                    return true;

            return false;
        };

        return dfs(0, 0, 0);
    }
};