
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool allowed[128][128] = {};

        for (auto& p : mappings) {
            allowed[p[0]][p[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; ++i) {
            int j = 0;

            while (j < m) {
                char a = sub[j];
                char b = s[i + j];

                if (a != b && !allowed[a][b]) {
                    break;
                }

                ++j;
            }

            if (j == m) {
                return true;
            }
        }

        return false;
    }
};
