// 3360. Stone Removal Game
class Solution {
public:
    bool canAliceWin(int n) {
        // starting with 10 stones if alice cannot remove then we return false as alice loses
        // else reduce totalStones by 10 and reduce 10 to 9
        // check for bob if we cannot remove then return true as bob loses
        // else reduce totalStones by 9 and reduce 9 to 8
        // and repeat till n >= 0 and since total stones are just max 50
        // therefore no need to worry about 10 being reduced to -ve and not finding who wins
        // so return true or false at last (doesn't matter) 
        int maxRemove = 10;
        while(n >= 0){
            if(n < maxRemove) return false;
            n -= maxRemove;
            maxRemove--;
            if(n < maxRemove) return true;
            n -= maxRemove;
            maxRemove--;
        }
        return true;
    }
};