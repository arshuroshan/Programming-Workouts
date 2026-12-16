
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int ans = 1, prev = 0;
        int i = 0;

        while (i < n) {
            int j = i;

            while (j + 1 < n && nums[j] <= nums[j + 1]) {
                j++;
            }

            int len = j - i + 1;
            ans = max(ans, min(n, len + 1));

            if (i > 0) {
                bool canMerge = prev == 1 || len == 1;

                if (i >= 2 && nums[i - 2] <= nums[i]) {
                    canMerge = true;
                }

                if (i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                    canMerge = true;
                }

                if (canMerge) {
                    ans = max(ans, prev + len);
                }
            }

            prev = len;
            i = j + 1;
        }

        return ans;
    }
};
