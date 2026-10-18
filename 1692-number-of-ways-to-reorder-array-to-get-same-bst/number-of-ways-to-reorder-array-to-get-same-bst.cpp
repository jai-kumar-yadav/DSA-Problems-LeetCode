class Solution {
private:
    long long mod = 1e9 + 7;
    vector<vector<long long>> table;

    // Helper to calculate combinations using Pascal's Triangle
    long long combination(int n, int k) {
        if (k > n || k < 0) return 0;
        if (k == 0 || k == n) return 1;
        if (table[n][k] != -1) return table[n][k];
        return table[n][k] = (combination(n - 1, k - 1) + combination(n - 1, k)) % mod;
    }

    long long solve(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return 1;

        vector<int> left, right;
        int root = nums[0];

        for (int i = 1; i < n; i++) {
            if (nums[i] < root) {
                left.push_back(nums[i]);
            } else {
                right.push_back(nums[i]);
            }
        }

        long long leftWays = solve(left);
        long long rightWays = solve(right);

        int L = left.size();
        int R = right.size();

        // Ways to interleave left and right subtrees multiplied by their respective valid permutations
        long long ways = (combination(L + R, L) * leftWays) % mod;
        ways = (ways * rightWays) % mod;

        return ways;
    }

public:
    int numOfWays(vector<int>& nums) {
        int n = nums.size();
        table.resize(n + 1, vector<long long>(n + 1, -1));
        // Subtract 1 because the problem asks for ways to *reorder* nums (excluding the original array itself)
        return (solve(nums) - 1 + mod) % mod;
    }
};