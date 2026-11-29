// 218. The Skyline Problem
class Solution {
public:
    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {
        // we need to create a outline map of buildings 
        // for that every time the height changes from the current height we put a marker there
        // and from the examples we always mark after knowing what the current height is 
        // after analyzing all the changes in the height at a point 
        // meaning if a taller building ends we mark with the height of the next heighest build 
        // at that point 
        // for this first we store the start and end of buildings along with height to know
        // when a building start and with what height same for ending of a building  
        // startPoint 0 height
        // endPoint 1 height
        // 0 means start 1 means end of a building 
        // then we need to sort this based on first the position left to right (inc pos)
        // if pos is same then we consider start and end , we need to prioritize starting
        // since if a the highest building ends we need to know whats the next best height
        // and if another building started at the same point we will miss it as it would not be stored at that time
        // if the pos is same and two building are starting then we need to give priority to highest one cause the smaller building will be shadowed by larger one and since its contribution can be considered later as well because it does not change anything right now
        // if the pos is same and two building are ending then we need to give priority to smallest one since it will be over shadowed by the larger one and therefore its marking will not be useful therefore we process and remove them first 
        // since we sorted the buildings outline
        // we start with one by one and store all the currenlty started buildings in a map
        // sorted based on height , map since 2 buildings with same height can be there 
        // if a building starts then first store it and if it is larger than the highest one stored in map we put a mark there 
        // if a building ends we reduce it from map and if count for a height becomes 0 
        // we remove it to maintain sorting order 
        // and if the ended building was the largest and we do have not another building with same height then we put a new marker with the next largest building (or 0)
        vector<vector<int>>skymap; 
        for(auto& building:buildings){
            skymap.push_back({building[0],0,building[2]});
            skymap.push_back({building[1],1,building[2]});
        }
        sort(skymap.begin(),skymap.end(),[](const vector<int>& a,const vector<int>& b){
            if(a[0] != b[0]) return a[0] < b[0];
            if(a[1] != b[1]) return a[1] < b[1];
            if(a[1] == 0){
                return a[2] > b[2];
            }
            else{
                return a[2] < b[2];
            }
        });

        int heighestBuilding = 0;
        map<int,int,greater<int>>map; // height , freq
        buildings.clear();
        for(auto &building:skymap){
            heighestBuilding = map.empty() ? 0 : map.begin()->first;
            if(building[1] == 0){ // new building starts
                map[building[2]]++; // store the height
                if(heighestBuilding < building[2]) buildings.push_back({building[0],building[2]});
            }
            else{
                map[building[2]]--;
                if(map[building[2]] == 0) map.erase(building[2]);
                if(heighestBuilding == building[2] && !map.count(building[2])) {
                    int nexthighestBuilding = map.empty() ? 0 : map.begin()->first;
                    buildings.push_back({building[0],nexthighestBuilding});
                }
            }
        }
        return buildings;
    }
};