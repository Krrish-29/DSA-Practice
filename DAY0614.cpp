// 2284. Sender With Largest Word Count
class Solution {
public:
    string largestWordCount(vector<string>& messages, vector<string>& senders) {
        // senders[i] sends messages[i] 
        // but the same sender can appear more than once 
        // therefore using a map go through each message at a time and count the words in each message
        // and add word count for messages[i] for senders[i] in map <string,int>
        // after processing all messages go through word count for all senders in map
        // if the count < it.second we store it and update the sender name
        // if count == it.second then take max of previous sender stored and current sender for lexi largest name
        unordered_map<string,int>map;
        int size = messages.size();
        for(int i = 0; i < size; i++){
            int words = 0;
            string word;
            for(char &c:messages[i]){
                if(c == ' ') {
                    if(!word.empty()) words++;
                    word = "";
                }
                else word += c;
            }
            if(!word.empty()) words++;
            map[senders[i]]+=words;
        }
        int count = 0;
        string name;
        for(auto &it:map){
            if((count < it.second)){
                name = it.first;
                count = it.second;
            }
            else if(count == it.second){
                name = max(name,it.first);
            }
        }
        return name;
    }
};