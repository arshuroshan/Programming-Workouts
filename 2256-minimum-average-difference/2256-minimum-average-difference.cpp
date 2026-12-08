
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long total = accumulate(nums.begin(), nums.end(), 0LL);
        long long prefix = 0;

        int result = 0;
        long long best = LLONG_MAX;

        for (int i = 0; i < n; ++i) {
            prefix += nums[i];

            long long left = prefix / (i + 1);
            long long right = (i == n - 1) ? 0 : (total - prefix) / (n - i - 1);

            long long diff = abs(left - right);

            if (diff < best) {
                best = diff;
                result = i;
            }
        }

        return result;
    }
};
