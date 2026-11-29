// 4106. Find Mismatched Segments Between Two Strings
class Solution {
public:
    vector<vector<string>> findMismatchedSegments(string s1, string s2) {
        // traverse both strings simultaneously and when we find that s1[i] != s2[i] 
        // add s1[i] to subString1 and s2[i] to subString2 and when s1[i] == s2[i]
        // and to subString1 is not empty add both to subString1, to subString2 to 
        // misMatch vector<vector<string>>
        // also check at the end considering there can be a seq lasting till last elements
        // the essence is the seq of s1 and s2 which do not match are stored and 
        // whenever we find matching seq again we add the miss matched seq to store
        vector<vector<string>> misMatch;
        int size = s1.size();
        string sub1,sub2;
        for(int i = 0; i < size; i++){
            if(s1[i] == s2[i]){
                if(!sub1.empty()){
                    misMatch.push_back({sub1,sub2});
                    sub1 = "";
                    sub2 = "";
                }
            }
            else{
                sub1 += s1[i];
                sub2 += s2[i];
            }
        }
        if(!sub1.empty()){
            misMatch.push_back({sub1,sub2});
            sub1 = "";
            sub2 = "";
        }
        return misMatch;
    }
};