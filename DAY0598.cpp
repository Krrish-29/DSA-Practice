// 3693. Climbing Stairs II
class Solution {
private:
    vector<int>dp;
    long long helper(int& n, vector<int>& costs, int idx){
        if(idx == n) return 0;
        if(dp[idx] != -1) return dp[idx];
        long long minCost = INT_MAX;
        // we add the cost of step we will jump before, thats why at step n we return 0 
        // we could also get the cost of curr step before and return costs[n-1] at step n both will lead to same result
        if(idx+1 <= n) minCost = min(minCost,costs[idx] + 1 + helper(n,costs,idx+1));
        if(idx+2 <= n) minCost = min(minCost,costs[idx+1] + 4 + helper(n,costs,idx+2));
        if(idx+3 <= n) minCost = min(minCost,costs[idx+2] + 9 + helper(n,costs,idx+3));
        return dp[idx] = minCost;
    }
public:
    int climbStairs(int n, vector<int>& costs) {
        // 1 based indexing is important
        // due to overlapping nature of problem it is a dp problem
        // for each jump we make to step x+1 costs us costs[x] or step x will be costs[x-1]
        // if we jump 1 step to idx+1 then curr cost will be cost[idx] + 1  
        // if we jump 2 steps to idx+2 then curr cost will be cost[idx+1] + 4  
        // if we jump 1 step to idx+3 then curr cost will be cost[idx+2] + 9 
        // 1 4 9 because (j-i) for 1 2 and 3 steps costs 1 4 9 respectively 

        // recursive dp is easy just apply 3 states logic, base case for n
        // dp.assign(n+1,-1);
        // return helper(n,costs,0);

        // for iterative with dp array initalize with dp[0] dp[1] and dp[2]
        // if(n == 1) return costs[0] + 1;
        // dp[0] = 0;
        // dp[1] = costs[0] + 1;
        // dp[2] = min(costs[1] + 4,costs[1] + dp[1] + 1);
        // for(int step = 3; step <= n; step++){
        //     dp[step] = costs[step-1] + min({dp[step-1] + 1, dp[step-2] + 4, dp[step-3]+ 9});
        // }
        // return dp[n];

        // from above we can see only 4 states are needed   
        if(n == 1) return costs[0] + 1;
        int dp0 = 0;
        int dp1 = costs[0] + 1;
        int dp2 = min(costs[1] + 4,costs[1] + dp1 + 1);
        int dp3;
        if(n == 2) return dp2;
        for(int step = 3; step <= n; step++){
            dp3 = costs[step-1] + min({dp2 + 1, dp1 + 4, dp0 + 9});
            dp0 = dp1;
            dp1 = dp2;
            dp2 = dp3;
        }
        return dp3;
    }
};