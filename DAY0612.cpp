// 4121. Minimum Cost to Make All Array Elements Equal
class Solution {
public:
    long long minCost(vector<int>& nums) {
        // we need to select any elem b/w 1 and size-1 and replace all the elems to its left with cost of i * nums[i]
        // and replace the elems to its right with cost (n-1-i) * nums[i], using sliding window
        // so we need to find seq/group of numbers with consecutive numbers same and the left most elem can be used to transform the 
        // left side to reduce the cost and right most elem would allow us to reduce right side cost, for converting the whole array into same number
        // since we cannot use 1 and size-1 so we start from left = 1, right = 1 till right < size-1 and increase the right till the right+1 
        // elem is same, if not then we know that elems b/w left and right we have right now form a valid consecutive number group we want
        // so the right size cost would be size-right-1 (number of elems to right) * nums[right] 
        // but there is an edge case in left side, for the first seq that we get since we dont know about nums[0] it might be 
        // nums[left] == nums[0] and we might end up count it so we need to add a condition to count left side part only 
        // when nums[left] != nums[left-1] this technically only works for the first part as later any seq we get would 
        // obviously have left-1 different from left otherwise it would have been the part of seq
        // also after the cost is counted the left needs to point to the start of the next seq which would be right+1
        // at last if the left != size - 1 means there is one last seq of elems that extends till the nums[size-1] due to the condition
        // nums[right] == nums[right+1] and right < size-1, right can access size-1 but not process it in the loop
        // so outside loop we process it, with two possiblities 
        // one if the left stayed at 1 and nums[left] == nums[left-1] that means the whole array is same 
        // two that we had a normal seq and just need to find the left side cost as right size extends upto size-1, here left can be b/w 1 and size-2
        // but nums[left] != nums[left-1]
        

        // now consider a seq, a b c d x p q r s, if we select x 
        int size = nums.size();
        long long cost = LLONG_MAX,currCost;
        int left=1,right=1;
        for(; right < size-1; right++){
            if(nums[right] == nums[right+1]) continue;
            else{
                currCost = 0;
                if(nums[left-1] != nums[left]){
                    currCost += left*1LL*nums[left];
                }
                currCost += (size-right-1)*1LL*nums[right];
                cost = min(cost,currCost);
                left = right+1;
            }
        }
        if(left != size-1){ // last contiguous block 
            if(left == 1 && nums[left-1] == nums[left]) currCost = 0; // whole array same
            else currCost = left*1LL*nums[left]; // the last block started somewhere b/w 1 and size-2
            cost = min(cost,currCost);
        }
        return cost;
    }
};