// 3091. Apply Operations to Make Sum of Array Greater Than or Equal to k
class Solution {
public:
    int minOperations(int k) {
        // starting with one 1 the amount of ones needed will be k
        // if we increment 1 to 2 then the amount of duplicates needed will be k/2
        // since we need to make the total sum to be >= k we do ceil(k/2)
        // and therefore every time we increase the num the amount needed to 
        // sum upto k reduces we need to find the sweet spot to minimize the operations
        // the amount of time we increment will be num - 1 , -1 since it already starts with 1
        // the duplicate operation will be done ceil((float)k/num) -1 times , -1 again since the first num will already we at num   
        if(k == 1) return 0;
        int op = INT_MAX,increment,duplicates; 
        for(int num = 1; num < k; num++){
            increment = num;
            duplicates = ceil((float)k/num); //k%num == 0 ? k/num : k/num + 1;
            op = min(op,increment + duplicates - 2);
        }
        return op;
    }
};