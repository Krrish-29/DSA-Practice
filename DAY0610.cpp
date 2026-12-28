// 4113. Game of Divisible Sums
class Solution {
private:
    vector<vector<long long>>dp;
    long long helper(vector<int>& nums,int idx,int turn){
        if(idx >= nums.size()) return 0;
        if(dp[idx][turn] != INT_MIN) return dp[idx][turn];
        long long diff = (turn % 2 == 0) ? LLONG_MIN : LLONG_MAX;
        int sum = 0;
        int nextTurn = -1;

        // take only one elem
        {
            sum = nums[idx]; 
            nextTurn = (sum % 3 == 0) ? (turn+1)%2 : turn;
            diff = (turn % 2 == 0) ? max(diff,sum + helper(nums,idx+1,nextTurn)) : min(diff,-sum + helper(nums,idx+1,nextTurn));
        }

        if( idx+1 < nums.size() ) {
            sum = nums[idx] + nums[idx+1]; 
            nextTurn = (sum % 3 == 0) ? (turn+1)%2 : turn;
            diff = (turn % 2 == 0) ? max(diff,sum + helper(nums,idx+2,nextTurn)) : min(diff,-sum + helper(nums,idx+2,nextTurn));
        }
        return dp[idx][turn] = diff;
    }
public:
    long long maxDifference(vector<int>& nums) {
        // the problem needs alice score - bob score and each player will play to maximize their score
        // since each player has option to either take one or two leftmost elems 
        // the problem becomes overlapping therefore we use dp and memoization
        // starting with 0 idx and turn 0(alice), and turn 1 is for bob
        // if the sum becomes is %3 == 0 then the turn moves to next player (turn+1)%2 else it remains to same player
        // and if its currently alice's turn then we try to maximize the diff b/w the score and if bob plays then to 
        // maximize his score the diff should become minimize and the sum would be added as -ve to reduce the diff
        dp.assign(nums.size(),vector<long long>(2,INT_MIN));
        return helper(nums,0,0);
    }
};