#include "bits/stdc++.h"

using namespace std;

streambuf* cinbuf;
streambuf* coutbuf;

ifstream in;
ofstream out;

void redirectStreamsToFiles(string inputFileName, string outputFileName){
in.open(inputFileName);
    if (!in) {
        cerr << "Failed to open input file\n";
        exit(1);
    }
    cinbuf = cin.rdbuf(); // Save old cin buffer
    cin.rdbuf(in.rdbuf()); // Redirect cin

    out.open(outputFileName);
    if (!out) {
        cerr << "Failed to open output file\n";
        exit(1);
    }
    coutbuf = cout.rdbuf(); // Save old cout buffer
    cout.rdbuf(out.rdbuf()); // Redirect cout
};

void resetStream(){
	 cin.rdbuf(cinbuf);
    cout.rdbuf(coutbuf);

    in.close();
    out.close();
}


int partition(vector<int> &v, int start, int end){

	int piv = v[start];
	int i = start +1;

	for(int j= start+1; j <= end; j++){
		if(v[j] < piv){
			swap(v[i], v[j]);
			i++;
		}
	}
	swap(v[i-1], v[start]);
	return i-1;

}

void quick_sort(vector<int> &v, int start, int end){

	if(start < end){

			int piv = partition(v,start, end);
			quick_sort(v,start, piv-1);
			quick_sort(v,piv+1, end);
	}

}

int threeSumClosest(vector<int> &A, int B) {
    
    sort(A.begin(), A.end());
    
    int res = A[0] + A[1] + A[2];
    for(int i=0; i < A.size(); i++){
        int first = A[i];
        int left = i+1, right = A.size()-1;
        
        while(left < right){
            long sum = first + A[left] + A[right];
            
            if(sum == B) return sum;
            
            if(abs(sum -B) < abs(res-B)) {
                res = sum;
                // cout << "Res " << res << endl;
            }
            
            if(sum > B){
                right--;
            }else{
                left++;
            }
             
        }
        
    }   
	return res; 
}


int main(){
	redirectStreamsToFiles("input.txt", "output.txt");
	
	
	int size;
	cin >> size;
	vector<int> vec;
	for(int i =0 ; i < size; i++){
			int temp;
			cin >> temp;
			vec.push_back(temp);
	}

	quick_sort(vec,0,vec.size()-1);

	

	for(auto a : vec){
		cout << a <<", ";
	}
	cout << "\n" << threeSumClosest(vec,0);
	resetStream();
	return 0;
}
