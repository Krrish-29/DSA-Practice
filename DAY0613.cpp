// 4120. Count Dominant Elements
class Solution {
public:
    int countDominantElements(vector<int>& nums) {
        // edge cases are if nums size is 1 or 2 else we can normal use a loop with the condition 
        // and for size == 1 it is normally dominant
        // for size 2 at least one will be dominant if both are same then +1 
        // then inside loop for size 3 or more, for i == 0 and i == size-1 we can only use nums[1] and nums[size-2] 
        // neighbours respectively else we have to use (nums[i-1] + nums[i+1])/2.0 >= nums[i]
        int size = nums.size();
        if(size == 1) return 1;
        if(size == 2) return 1+(nums[0] == nums[1]);
        float neighborsAverage = 0;
        int dominant = 0;
        for(int i = 0; i < size; i++){
            if(i == 0){
                if(nums[1] <= nums[0]) dominant++;
            } 
            else if(i == size-1){
                if(nums[size-2] <= nums[size-1]) dominant++;
            }
            else{
                neighborsAverage = (nums[i-1]+nums[i+1])/2.0;
                if(neighborsAverage <= nums[i]) dominant++;
            }
        }
        return dominant;
    }
};