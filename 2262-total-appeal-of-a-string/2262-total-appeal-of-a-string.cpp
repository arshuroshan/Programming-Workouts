#include <array>
#include <string>

using namespace std;

class Solution {
public:
    long long appealSum(string s) {
        const int n = static_cast<int>(s.size());
        array<int, 26> last;
        last.fill(-1);

        long long total = 0;
        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            total += static_cast<long long>(i - last[c]) * (n - i);
            last[c] = i;
        }
        return total;
    }
};