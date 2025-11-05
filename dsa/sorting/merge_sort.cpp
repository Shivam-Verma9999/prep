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
    cout << "\nrand: " << rand() ;
	resetStream();
	return 0;
}
