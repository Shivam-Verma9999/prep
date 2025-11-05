#include <bits/stdc++.h>

using namespace std;
class Solution {
public:
    vector<vector<pair<int, int>>>dp;
    pair<int, int> findMinCost(int startInd, int endInd, vector<int> &arr){
        if(startInd == endInd) return {arr[startInd],0};
        cout << startInd <<" "<< endInd << endl;
        if(dp[startInd][endInd].first != -1) return dp[startInd][endInd];
        int minCost = INT_MAX;
        int mxLeafNode = INT_MIN;
        for(int i= startInd; i < endInd; i++){
            auto left  = findMinCost(startInd, i,arr);
            auto right = findMinCost(i+1, endInd, arr);
            minCost = min(minCost, left.second + right.second + (left.first * right.first) );
            mxLeafNode = max(mxLeafNode, max(left.first, right.first) );
        }
        return dp[startInd][endInd] = {mxLeafNode, minCost};
    }
    int mctFromLeafValues(vector<int>& arr) {
        int n = arr.size();
        dp.resize(n, vector<pair<int,int>>(n,{-1,-1}));
        return findMinCost(0,n-1, arr).second;
    }
};

int main (){
  int n =2;
  vector<int> vec = {4,11};
  Solution sol;
  cout << sol.mctFromLeafValues(vec) << endl; 
}