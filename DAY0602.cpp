// 3364. Minimum Positive Sum Subarray 
class Solution {
public:
    int minimumSumSubarray(vector<int>& nums, int l, int r) {
        // the condition is not monotonic for sliding window therefore we brute force it
        // the variance of window causes problem with sliding window as there is not a specific condition
        // to decrease the window or no fixed window
        // starting with i we increase window size along with keeping sum
        // anytime window size is b/w l and r and sum is also > 0 we try to find the min 
        int size = nums.size(),currSum = 0,currWindow = 0,minSum = INT_MAX;
        for(int i = 0; i < size; i++){
            currSum = 0;
            currWindow = 0;
            for(int j = i; j < size; j++){
                currSum += nums[j];
                currWindow++;
                if(currWindow >= l && currWindow <= r && currSum > 0) minSum = min(minSum,currSum);
            }
        }
        return minSum == INT_MAX ? -1 : minSum;
    }
};