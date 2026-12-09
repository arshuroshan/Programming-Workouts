
class Solution {
    static constexpr long long MOD = 1000000007;

    struct Node {
        long long sum = 0;
        long long square = 0;
        long long lazy = 0;
    };

    vector<Node> tree;

    void apply(int p, int l, int r, long long val) {
        long long len = r - l + 1;
        tree[p].square = (tree[p].square + 2 * val * tree[p].sum % MOD + val * val % MOD * len) % MOD;
        tree[p].sum = (tree[p].sum + val * len) % MOD;
        tree[p].lazy += val;
    }

    void push(int p, int l, int r) {
        if (tree[p].lazy == 0 || l == r)
            return;

        int mid = (l + r) / 2;
        apply(p * 2, l, mid, tree[p].lazy);
        apply(p * 2 + 1, mid + 1, r, tree[p].lazy);
        tree[p].lazy = 0;
    }

    void update(int p, int l, int r, int ql, int qr) {
        if (ql > r || qr < l)
            return;

        if (ql <= l && r <= qr) {
            apply(p, l, r, 1);
            return;
        }

        push(p, l, r);

        int mid = (l + r) / 2;

        update(p * 2, l, mid, ql, qr);
        update(p * 2 + 1, mid + 1, r, ql, qr);

        tree[p].sum = (tree[p * 2].sum + tree[p * 2 + 1].sum) % MOD;
        tree[p].square = (tree[p * 2].square + tree[p * 2 + 1].square) % MOD;
    }

public:
    int sumCounts(vector<int>& nums) {
        int n = nums.size();
        tree.resize(4 * n + 5);

        unordered_map<int, int> last;
        long long answer = 0;

        for (int i = 0; i < n; ++i) {
            int start = last.count(nums[i]) ? last[nums[i]] + 1 : 0;

            update(1, 0, n - 1, start, i);

            answer = (answer + tree[1].square) % MOD;
            last[nums[i]] = i;
        }

        return static_cast<int>(answer);
    }
};
