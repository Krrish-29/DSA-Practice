// 2243. Calculate Digit Sum of a String
class Solution {
public:
    string digitSum(string s, int& k) {
        // traverse s while keeping track of items processed, convert chars to numbers and sum them up
        // then when the items size becomes k reconvert the sum to string and keep it in another string
        // repaeat till all s is traversed also add a extra check at last since the last group of elems
        // may not be equal to k
        // add a base case if the s size is <= k we return s
        // now the new string we made with sums can be refed to the same function logic.
        if(s.size() <= k) return s;
        string newStr;
        int groupSize = 0,groupSum = 0;
        for(int i = 0; i < s.size(); i++){
            groupSum += (s[i]-'0');
            groupSize++;
            if(groupSize == k){
                newStr += to_string(groupSum);
                groupSum = 0;
                groupSize = 0;
            }
        }
        if(groupSize != 0){
            newStr += to_string(groupSum);
        }
        return digitSum(newStr,k);
    }
};