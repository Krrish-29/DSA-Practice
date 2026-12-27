// 4111. Count Consistent Subarrays I
class Solution {
public:
    int countConsistent(vector<int>& nums) {
        // brute force all windows with finding sum and & values and counting when matched
        int size = nums.size();
        int subAnd = 0,count = 0,minVal;
        for(int i = 0; i < size; i++){
            subAnd = nums[i];
            minVal = nums[i];
            for(int j = i; j < size; j++){
                minVal = min(minVal,nums[j]);
                subAnd &= nums[j];
                if(subAnd == minVal) count++;
            }
        }
        return count;
    }
};