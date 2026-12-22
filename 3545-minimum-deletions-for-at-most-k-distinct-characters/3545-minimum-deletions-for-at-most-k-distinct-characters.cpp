#include <algorithm>
#include <array>
#include <string>

using namespace std;

class Solution {
public:
    int minDeletion(string s, int k) {
        array<int, 26> freq{};
        for (char c : s) {
            ++freq[c - 'a'];
        }

        int distinct = 0;
        for (int f : freq) {
            if (f > 0) {
                ++distinct;
            }
        }

        if (distinct <= k) {
            return 0;
        }

        sort(freq.begin(), freq.end());

        // Unused letters have frequency 0 and sit at the front,
        // so summing the first (26 - k) entries removes all but the top k.
        int deletions = 0;
        for (int i = 0; i < 26 - k; ++i) {
            deletions += freq[i];
        }

        return deletions;
    }
};