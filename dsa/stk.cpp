#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestValidParentheses(string s) {
        stack<pair<char, int>> stk;
        stack<pair<int,int>> popped;
        int length= s.size();
        int res = 0;

        for(int i=0; i < length; i++){
            char c = s[i];
            if(stk.empty() || c =='('){
                stk.push({c,i});
                continue;
            }

            if(c == ')' && !stk.empty() && stk.top().first=='('){
                auto top = stk.top();
                stk.pop();
                
                //current pop interval
                pair<int, int> cur_pop = {top.second, i};   
                
                if(popped.empty()){
                    popped.push(cur_pop);
                    res = max(res, cur_pop.second-cur_pop.first+1);
                    cout << " empty pop inserting new" << (cur_pop.second-cur_pop.first+1) << "\n";
                    continue;
                }

                auto last_pop = popped.top();
                if(last_pop.second+1 == cur_pop.first){
                    // side by side pop
                    popped.pop();
                    popped.push({last_pop.first, cur_pop.second});
                    res = max(res, cur_pop.second - last_pop.first +1);
                    cout << "side by side pop merging old: "<< (last_pop.second - last_pop.first + 1) << " curr "<< (cur_pop.second-cur_pop.first+1)<< "new " << (cur_pop.second - last_pop.first +1)  <<" \n";
                }else if(cur_pop.first < last_pop.first && last_pop.second < cur_pop.second){
                    //popped including last one, also check side by side pop condition for second last one
                    popped.pop();
                    cout <<" last popped inner interval\n";
                    if(!popped.empty()){
                        auto second_last_pop = popped.top();
                        cout << "= s pop" << second_last_pop.first << "-" << second_last_pop.second << endl;
                        if(second_last_pop.second+1 == cur_pop.first){
                            popped.pop();
                            popped.push({second_last_pop.first, cur_pop.second});
                            res = max(res,cur_pop.second - second_last_pop.first +1 );
                            cout << " merging second last" + (cur_pop.second - second_last_pop.first +1) <<"\n";
                        }else{ 
                            popped.push({cur_pop.first,cur_pop.second});   
                            res = max(res,cur_pop.second-cur_pop.first+1);
                        }
                    }else{
                        res = max(res, cur_pop.second- cur_pop.first +1);
                        popped.push(cur_pop);
                    }

                }else{
                    popped.push(cur_pop);
                    res = max(res,cur_pop.second-cur_pop.first+1);
                }
        

            }else{
                stk.push({c,i});
            }
        }
        return res;
    }
};

int main(){
    string s =")(())))(())())";
    Solution sol;
    cout << sol.longestValidParentheses(s);
}