// 1737. Change Minimum Characters to Satisfy One of Three Conditions
class Solution {
private:
    int getOps(vector<int>& prefixS1, vector<int>& prefixS2){
        int minOps = INT_MAX, s1ops, s2ops;
        for(int alpha = 0; alpha < 25; alpha++){
            // all chars larger than alpha in s1 will be converted to alpha
            // and all chars equal to or less than alpha in s2 will be converted to alpha + 1
            // therefore alpha goes upto 24 (y).
            s1ops = prefixS1[25] - prefixS1[alpha];
            s2ops = prefixS2[alpha];
            minOps = min(minOps,s1ops+s2ops);
        }
        return minOps;
    }
public:
    int minCharacters(string a, string b) {
        // for condition3 count freq of all chars, find the most occuring char including both
        // take s1.size() + s2.size() - freq of most occuring char
        // for condition 1 and condition 2 the working can be seen same 
        // condition 1 becomes 2 if the strings are swapped
        // so we need to solve for condition 1 only, and swap strings for condition 2
        // now we need to make string s1 all chars smaller than s2 chars
        // for that we can use freq of chars in s1 and s2 and find some 
        // middle ground char which if all s1 chars greater are converted to
        // and all chars in s2 smaller or equal to it are converted to its next char
        // will lead to lowest operations
        // since a range of chars will be converted rather than counting the freq use prefix
        // where prefix[i] tell how many chars are equal and smaller than 'a'+i are there
        // so in s1 we will find all chars larger than curr selected char using
        // prefixS1[25] or total chars - prefixS1[curr selected char] 
        // for finding chars equal to and smaller than curr selected char in s2 which 
        // will be converted to next char after curr selected, prefixS2[curr selected]
        // and since we are going to convert the chars of s2 to next char after the 
        // curr selected char can only go upto 'y' since chars in s2 can be at max converted to 'z'
        string& s1 = a;
        string& s2 = b;        

        vector<int>freq(26,0);
        vector<int> prefixS1(26,0), prefixS2(26,0);

        for(char& c:s1) freq[c-'a']++;

        prefixS1[0] = freq[0];
        for(int i = 1; i < 26; i++) prefixS1[i] = prefixS1[i-1] + freq[i];

        freq.assign(26,0);
        for(char& c:s2) freq[c-'a']++; 
        
        prefixS2[0] = freq[0];
        for(int i = 1; i < 26; i++) prefixS2[i] = prefixS2[i-1] + freq[i];
        
        int case1Ops = getOps(prefixS1,prefixS2); // condition 1
        int case2Ops = getOps(prefixS2,prefixS1); // condition 2

        // condition 3
        freq.assign(26,0);
        char mostFreqCharIndex = 'a';
        for(char& c:s1) {
            freq[c-'a']++;
            if(freq[c-'a'] > freq[mostFreqCharIndex - 'a']) mostFreqCharIndex = c;
        }
        for(char& c:s2) {
            freq[c-'a']++;
            if(freq[c-'a'] > freq[mostFreqCharIndex - 'a']) mostFreqCharIndex = c;
        }
        int case3Ops = (s1.size() + s2.size() - freq[mostFreqCharIndex-'a']);

        return min({case1Ops,case2Ops,case3Ops});
    }
};