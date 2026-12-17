class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> L(n, 1), R(n, 1);
        for (int i = 1; i < n; i++)
            L[i] = (i >= 2 && nums[i] - nums[i-1] == nums[i-1] - nums[i-2]) ? L[i-1] + 1 : 2;
        for (int i = n - 2; i >= 0; i--)
            R[i] = (i <= n - 3 && nums[i+1] - nums[i] == nums[i+2] - nums[i+1]) ? R[i+1] + 1 : 2;

        int ans = *max_element(L.begin(), L.end());
        for (int i = 0; i < n; i++) {
            if (i > 0) ans = max(ans, L[i-1] + 1);
            if (i < n - 1) ans = max(ans, R[i+1] + 1);
            if (i > 0 && i < n - 1) {
                int gap = nums[i+1] - nums[i-1];
                if (gap % 2 == 0) {
                    int d = gap / 2;
                    int left  = (i >= 2 && nums[i-1] - nums[i-2] == d) ? L[i-1] : 1;
                    int right = (i <= n - 3 && nums[i+2] - nums[i+1] == d) ? R[i+1] : 1;
                    ans = max(ans, left + 1 + right);
                }
            }
        }
        return min(ans, n);
    }
};