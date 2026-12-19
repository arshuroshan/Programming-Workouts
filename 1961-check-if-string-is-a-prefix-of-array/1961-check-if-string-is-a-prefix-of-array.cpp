
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int pos = 0;

        for (const string& word : words) {
            for (char c : word) {
                if (pos >= s.size() || s[pos] != c) {
                    return false;
                }
                pos++;
            }

            if (pos == s.size()) {
                return true;
            }
        }

        return false;
    }
};
