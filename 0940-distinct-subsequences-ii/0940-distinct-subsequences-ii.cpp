
class Solution {
public:
    int distinctSubseqII(string s) {
        const int MOD = 1e9 + 7;
        vector<long long> ending(26, 0);
        long long total = 0;

        for (char ch : s) {
            int idx = ch - 'a';
            long long current = (total + 1) % MOD;

            total = (total - ending[idx] + current + MOD) % MOD;
            ending[idx] = current;
        }

        return static_cast<int>(total);
    }
};
