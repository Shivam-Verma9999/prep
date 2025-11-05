#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    string findOrder(vector<string> &words) {
        map<char, vector<char>> graph;
        
        for(int x=0; x < words.size(); x++){
            string firstWord = words[x];
            for(char c : firstWord){
                if(graph.find(c) == graph.end()) graph[c] = vector<char>();
            }
            if(x+1 >= words.size())break;
            string secondWord = words[x+1];
            for(char c : secondWord){
                if(graph.find(c) == graph.end()) graph[c] = vector<char>();
            }
            int i,j;
            bool diff = false;
            for( j=0,i=0; i < firstWord.size() && j < secondWord.size() ; j++, i++){
                if(firstWord[i] != secondWord[j]){
                    cout << "inserting for: " << firstWord[i] << " with :'" <<secondWord[j] << "'" << endl; 
                    graph[firstWord[i]].push_back(secondWord[j]);
                    diff = true;
                    break;    
                }
            }
            
            if(!diff && firstWord.size() > secondWord.size()) return "";

            for( ;j< secondWord.size(); j++)
            if(graph.find(secondWord[j]) == graph.end()) graph[secondWord[j]] = vector<char>();
                
            for( ;i < firstWord.size(); i++)
                if(graph.find(firstWord[i]) == graph.end()) graph[firstWord[i]] = vector<char>();
        }
       /**
        *
        * d->a
        * d->b
        * a->b
        * b->c
        */
        
        
        queue<char> q;
        vector<int> inDegree(26,-1);
        vector<char> order;
        for(auto pair: graph){
             if(inDegree[pair.first-'a'] == -1) inDegree[pair.first-'a'] =0;
            for(auto c : pair.second){
                if(inDegree[c-'a'] == -1) inDegree[c-'a'] =0;
                inDegree[c-'a']++;
            }
        }
        for(auto c: inDegree){
            cout << c << " "; 
        }
        cout << endl;
        
        
        for(int i=0; i < inDegree.size(); i++)
            if(inDegree[i] ==0) q.push('a' + i);
        
        while(!q.empty()){
            auto top = q.front();
            q.pop();
            order.push_back(top);
            
            for(auto to : graph[top]){
                inDegree[to-'a']--;
                if(inDegree[to-'a'] ==0){
                    q.push(to);
                }
            }
            
        }
        

        for(int i=0; i < inDegree.size(); i++){
            if(inDegree[i] != -1 && inDegree[i] != 0) return "";
        }
        string res ="";
        for(auto s: order){
            res += s;
        } 
        return res;
            
        
    }
};

int main (){
    // vector<string> vec = {"dddc", "a", "ad", "ab", "b", "be", "cd", "cded"};
    vector<string> vec = {"ac", "a"};
    Solution s;
    cout << s.findOrder(vec) << endl;

    return 0;

}