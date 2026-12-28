#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> diff(n, 0);

        // 1. Mark coverage ranges of existing working bulbs
        for (int i = 0; i < n; ++i) {
            int v = lights[i];
            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);
                diff[l] += 1;
                if (r + 1 < n) {
                    diff[r + 1] -= 1;
                }
            }
        }

        // 2. Sweep coverage and add (dark_len + 2) / 3 bulbs per dark run
        int coverage = 0;
        int dark_len = 0;
        int added_bulbs = 0;

        for (int d : diff) {
            coverage += d;
            if (coverage == 0) {
                ++dark_len;
            } else {
                added_bulbs += (dark_len + 2) / 3;
                dark_len = 0;
            }
        }

        // Flush any trailing dark segment
        added_bulbs += (dark_len + 2) / 3;

        return added_bulbs;
    }
};