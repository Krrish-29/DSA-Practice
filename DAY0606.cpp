// 2914. Minimum Number of Changes to Make Binary String Beautiful
class Solution {
public:
    int minChanges(string s) {
        // due to the 10^5 string size the brute force approach will not work we have to optimize 
        // and since if the seq we currenlty are on is not even and the current char is not have for seq then the
        // best thing to do is to change it, therefore greedy 
        // start with a non alphabet char like # and if the current char is # we set the current char to the s[i]
        // and as well as start current size with 1 if the current char and s[i] stays same we increment current size
        // if not then we have to see if the current size is even then we can simply start a new seq from the s[i]
        // with size 1 if not then we have to spend one change to modify the s[i] to current char and reset the current
        // char as well current size to # and 0 with chnagesMade ++
        int size = s.size(),changes = 0,currSize = 0;
        char currChar = '#';
        for(int i = 0; i < size; i++){
            if(currChar == '#') {
                currChar = s[i];
                currSize++;
            }
            else if(currChar == s[i]){
                currSize++;
            }
            else{
                if(currSize % 2 == 1){
                    changes++;
                    currChar = '#';
                    currSize = 0;
                }
                else{
                    currChar = s[i];
                    currSize = 1;
                }
            }
        }
        return changes;
    }
};