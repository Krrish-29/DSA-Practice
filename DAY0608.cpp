// 2028. Find Missing Observations
class Solution {
public:
    vector<int> missingRolls(vector<int>& rolls, int mean, int n) {
        // the problem starts with m + n observations for a dice roll but only the m observations are given we have to find n obvs along with the mean of all m+n obvs is given so from that we can find out totalSum of all obvs as (m+n)*mean and then reduce the given m obvs to know how much the totalSum of n obvs is 
        // then to confirm if that sum is possible to get using values 1-6 and n rolls do totalSum/n in float
        // if the average gets above 6 or less than 1 then we cannot make the sum up
        // if yes then starting from the average we can store the avg at each step reduce the totalsum and n 
        // meaning till --n >= 0 we find average value at a point and store it and since the value is used
        // reduce it from total and calculate new avg
        // example if we want to spread 15 in 4 pos, starting with 15/4 => 3 but 3 cannot be placed at all pos
        // so we place it at pos 1 then, 15-3 => 12 and --4 => 3, we do 12/3 => 4 and placed at pos 2 then
        // 12-4 => 8 and --3 => 2, 8/2 => 4 is placed at pos 3 then, 8-4 => 4 and --2 => 1 so 4/1 => 4
        // is placed at pos 4 and total sum(4-4) becomes 0 as well as --1 becomes 0
        int m = rolls.size();
        int total = m + n;
        int totalSum = mean*total;
        int leftOver = 0;
        for(int i = 0; i < m; i++){
            leftOver += rolls[i];
        }
        totalSum -= leftOver; 
        float average = (float)totalSum/n;
        vector<int>observations(n);
        if( average > 6 || average < 1) return {};
        int currObv;
        while(--n >= 0){
            currObv = average;
            observations[n] = currObv;
            totalSum -= currObv;
            average = (float)totalSum/n;
        }
        return observations;
    }
};