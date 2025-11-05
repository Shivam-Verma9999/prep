#include <bits/stdc++.h>

using namespace std;
class Solution {
public:
	int minJumps(vector<int>& arr) {
		int n = arr.size();

		if (n == 1) return 0;  


		unordered_map<int, vector<int>> valueToIndices;
		for (int i = 0; i < n; i++) {
			valueToIndices[arr[i]].push_back(i);
		}


		queue<pair<int, int>> q;  
		vector<bool> visited(n, false);
		q.push({0, 0});  
		visited[0] = true;

		while (!q.empty()) {
			int currentIndex = q.front().first;
			int currentSteps = q.front().second;
			q.pop();


			if (currentIndex == n - 1) {
				return currentSteps;
			}




			if (valueToIndices.find(arr[currentIndex]) != valueToIndices.end()) {
				for (int nextIndex : valueToIndices[arr[currentIndex]]) {
					if (!visited[nextIndex]) {
						visited[nextIndex] = true;
						q.push({nextIndex, currentSteps + 1});
					}
				}
				valueToIndices.erase(arr[currentIndex]);
			}


			if (currentIndex + 1 < n && !visited[currentIndex + 1]) {
				visited[currentIndex + 1] = true;
				q.push({currentIndex + 1, currentSteps + 1});
			}


			if (currentIndex - 1 >= 0 && !visited[currentIndex - 1]) {
				visited[currentIndex - 1] = true;
				q.push({currentIndex - 1, currentSteps + 1});
			}
		}

		return -1;  
	}
};

int main(){
	vector<int> arr = {100,-23,-23,404,100,23,23,23,3,404};

	Solution sol;
	cout << sol.minJumps(arr);
	return 0;

}
