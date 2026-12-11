
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        if (n > m) return false;

        int a = 0, b = 0;

        for (char c : t) {
            if (b < n) {
                if (b < a + 1) {
                    b = a + 1;
                } else if (s[b] == c) {
                    ++b;
                }
            }

            if (a < n && s[a] == c) {
                ++a;
            }

            if (a == n || b == n) {
                return true;
            }
        }

        return false;
    }
};
