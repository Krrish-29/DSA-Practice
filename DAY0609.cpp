// 4117. Minimum Range After Sum Operations
class Solution {
public:
    int minRange(int a, int b, int c) {
        // the problem needs us to find a value of a b c where the diff b/w max and min value gives range
        // and we need to returen the minium range and any number can be replaced by the sum of other two
        // first if we rearrange the numbers with x < y < z , now to reduce the range using sum we can only reduce
        // the value of z ony if x+y < z then doing z = x+y and the range will be z-x => x+y-x => y
        // if we replace x with y+z then the max will be x and min will be y and range will be x-y => y+z-y => z
        // and similarly if we replace y with x+z the range will be again z
        // in both above cases the range will be z which is > y that we get in case 1
        // and if the z !> x+y then there is no way we can reduce the range z-x by replacing any number with sum of others

        int x = min({a,b,c});
        int z = max({a,b,c});
        int y = a + b + c - x - z;
        if(z > x + y) return y;
        return z - x;
    }
};