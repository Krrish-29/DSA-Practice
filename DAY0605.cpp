// 4112. Maximize Score After Zeroing Subtrees
class Solution {
private:
    int dfs(vector<vector<int>>& adj_list, vector<int>& op, vector<int>& score,int node) {
        int minVal = INT_MAX;
        int ans = score[node],subTreeSum = 0;
        for(int &nodes:adj_list[node]){
            subTreeSum = dfs(adj_list,op,score,nodes);
            minVal = min(minVal,subTreeSum);
            ans += subTreeSum;
        }
        if(op[node] == 1 && minVal !=INT_MAX){
            ans -= minVal;
        }
        if(op[node] == 0 && minVal < 0) {
            ans -= minVal;
        }
        return ans;
    }
public:
    int maxScore(vector<int>& parent, vector<int>& op, vector<int>& score) {
        // use dfs and get the sum of all child subtrees as well as curr node
        // and if the curr node has op == 1 then we have to remove any one child sum if there exists any
        // and to miximize total sum we find the minimum subtree sum child to be removed if there is any
        // and if op == 0 and any child subtree is -ve then we have to remove one with most -ve val to maximize the sum
        vector<vector<int>>adj_list(parent.size());
        for(int i = 0; i < parent.size(); i++){
            if(parent[i] == -1) continue;
            adj_list[parent[i]].push_back(i);
        }
        return dfs(adj_list,op,score,0);
    }
};