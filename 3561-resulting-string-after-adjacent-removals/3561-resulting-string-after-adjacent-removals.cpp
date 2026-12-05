
class Solution {
public:
    string resultingString(string s) {
        string result;

        for (char c : s) {
            if (!result.empty()) {
                int diff = abs(result.back() - c);

                if (diff == 1 || diff == 25) {
                    result.pop_back();
                    continue;
                }
            }

            result.push_back(c);
        }

        return result;
    }
};
