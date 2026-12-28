// 2567. Minimum Score by Changing Two Elements
class Solution {
public:
    int minimizeSum(vector<int>& nums) {
        // consider a array a b c p q r s t x y z, which is sorted 
        // we need to find low score which is minimum abs diff, and high score which is maximum abs score
        // considering we have to change 2 elements minimizing low and high score to make minimum total score
        // only a b c and x y z are important as if we shift a to b and z to y
        // the low score will become 0 and high score will become y-b from z-a
        // also we can shift a and b to c making low 0 and high z-c
        // same when y and z are shifted to x we get low 0 and high x-a
        // so we just need 3 largest and 3 smallest elements (can overlap) either using sorting or linear search 
        // a -> smallest 1, b -> smallest 2, c -> smallest 3
        // x -> largest 1, y -> largest 2, z -> largest 3

        int size = nums.size();
        // sort(nums.begin(),nums.end());
        // int smallest1 = nums[0], smallest2 = nums[1], smallest3 = nums[2]; // 3 smallest
        // int largest1 = nums[size-3], largest2 = nums[size-2], largest3 = nums[size-1]; // 3 largest

        int largest1 = INT_MIN, largest2 = INT_MIN, largest3 = INT_MIN;
        int smallest1 = INT_MAX, smallest2 = INT_MAX, smallest3 = INT_MAX;
        for(int i = 0; i < size; i++){
            if(largest3 < nums[i]) {
                largest1 = largest2;
                largest2 = largest3;
                largest3 = nums[i];
            }
            else if(largest2 < nums[i]){
                largest1 = largest2;
                largest2 = nums[i];
            }
            else if(largest1 < nums[i]){
                largest1 = nums[i];
            }

            if(smallest1 > nums[i]) {
                smallest3 = smallest2;
                smallest2 = smallest1;
                smallest1 = nums[i];
            }
            else if(smallest2 > nums[i]){
                smallest3 = smallest2;
                smallest2 = nums[i];
            }
            else if(smallest3 > nums[i]){
                smallest3 = nums[i];
            }
        }

        int score1 = largest3 - smallest3; // convert a and b to c 
        int score2 = largest1 - smallest1;// convert y and z to x
        int score3 = largest2 - smallest2; //convert a to b , z to y 
        return min({score1,score2,score3});
    }
};