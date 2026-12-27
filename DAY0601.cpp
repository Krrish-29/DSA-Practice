// 4103. Remove Elements by Type and Color
class Solution {
public:
    bool canRemoveAll(vector<int>& types, vector<int>& colors, vector<int>& groupSize) {
        // the problem simply says if there are groupsize amount of elems with same type and same color 
        // then they can be removed and after that the remaining parts join, meaning we need to use stack
        // either with vector<int> or tuple to store type, color and curr size
        // and if the type and color both match whats at the top of stack then we just increment the groupsize
        // and at the same time check if that group can be removed or not
        // if any of the color or type does not match or stack is empty then we insert {color[i], type[i], 1}; 
        // also for convince create prevEle and currEle and after adding elem or incrementing check at last for groupsize to pop the group

        // stack<vector<int>>pairStack;
        stack<tuple<int,int,int>>pairStack;
        int size = types.size();
        tuple<int,int,int> prevEle,currEle;
        for(int i = 0; i < size; i++){
            currEle = {types[i], colors[i], 1};
            if(pairStack.empty()) prevEle = {0,0,0};
            else prevEle = pairStack.top();

            // if(currEle[0] != prevEle[0] || currEle[1] != prevEle[1]){
            //     pairStack.push(currEle);
            // }
            // else{
            //     prevEle[2]++;
            //     pairStack.pop();
            //     pairStack.push(prevEle);
            // }
            if(get<0>(currEle) != get<0>(prevEle) || get<1>(currEle) != get<1>(prevEle)){
                pairStack.push(currEle);
            }
            else{
                get<2>(prevEle)++;
                pairStack.pop();
                pairStack.push(prevEle);
            }

            currEle = pairStack.top();
            if(groupSize[get<0>(currEle)] == get<2>(currEle)) pairStack.pop();
        }
        return pairStack.empty();
    }
};