class Solution {
public:
    int minMoves(vector<int>& nums) {
        int maxVal = nums[0];
        for (int num : nums) {
            maxVal = max(maxVal, num);
        }
        
        int totalMoves = 0;
        for (int num : nums) {
            totalMoves += (maxVal - num);
        }
        
        return totalMoves;
    }
};