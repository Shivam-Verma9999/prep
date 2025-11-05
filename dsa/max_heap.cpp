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


class Max_heap{
    private:
         vector<int> vec;
         int size=0;
    public:
        Max_heap(vector<int> v){
            this->vec= v;
            size = v.size();
        }

        bool hasElements(){
            return size>0;
        }

        void setVec(vector<int> v){
            this->vec = v;
            this->size = v.size();
        }

        void print(){
            for(int i =0; i < size; i++){
                cout << vec[i] <<", ";
            }
            cout << endl;
        }

        void max_heapify(int nodeId){
            int leftNodeId = 2*nodeId+1;
            int rightNodeId = 2*nodeId +2;
            int largest = nodeId;

            if(leftNodeId < size && vec[leftNodeId] > vec[nodeId]){
                largest = leftNodeId;
            }

            if(rightNodeId < size && vec[rightNodeId] > vec[largest]){
                largest = rightNodeId;
            }

            if(largest != nodeId){
                swap(vec[nodeId], vec[largest]);
                max_heapify(largest);
            }

        }

        void build_max_heap(){
            for(int i= size/2; i >=0; i-- ){
                max_heapify(i);
            }
        }

        int maximum(){
            if(size <=0){
                cout <<"'No elements in heap'" << endl;
                return -1;
            }
            return vec[0];
        }  
        
        int extract_maximum(){
             if(size <=0){
                cout <<"No elements in heap" << endl;
                return -1;
            }

            int max = vec[0];
            swap(vec[0], vec[size-1]);
            size--;
            max_heapify(0);
            return max;
        }

        void increase_val(int nodeId, int val){
            if(nodeId > size){
                cout << "heap has only " << size << " elements, can't insert" << endl;
            }
            if(val < vec[nodeId]){
                cout << "New value is less than the node, cant be inserted" << endl;
            }
            vec[nodeId] = val;
            while(nodeId >=0 && vec[nodeId/2] < vec[nodeId]){
                swap(vec[nodeId], vec[nodeId/2]);
                nodeId /=2;
            }
        }
};

void max_heapify(vector<int> &vec, int nodeId, int size){

    int leftNodeId = 2*nodeId+1;
    int rightNodeId = 2*nodeId +2;
    int largest = nodeId;

    if(leftNodeId < size && vec[leftNodeId] > vec[nodeId]){
        largest = leftNodeId;
    }

    if(rightNodeId < size && vec[rightNodeId] > vec[largest]){
        largest = rightNodeId;
    }

    if(largest != nodeId){
        swap(vec[nodeId], vec[largest]);
        max_heapify(vec, largest, size);
    }

}

void build_max_heap(vector<int> &vec){
    int size = vec.size();
    for(int i= size/2; i >=0; i-- ){
        max_heapify(vec,i,size);
    }
}



int main(){
	redirectStreamsToFiles("input.txt", "output.txt");

    priority_queue<int, vector<int>, greater<int> > minP;
    // minP.swap()

	int size;
	cin >> size;
	vector<int> vec;
	for(int i =0 ; i < size; i++){
			int temp;
			cin >> temp;
			vec.push_back(temp);
	}
    //  for(auto a : vec){
    //     cout << a << ", ";
    // }
    // cout << endl;
    
    // build_max_heap(vec);

    Max_heap mheap(vec);
    mheap.build_max_heap();
    mheap.print();

    mheap.increase_val(6,300);
    mheap.print();

    while(mheap.hasElements()){
        cout << "m " << mheap.extract_maximum() << endl;
    }
    mheap.print();
    cout << "max " << mheap.maximum();

    cout << (1<<1);

	resetStream();
	return 0;
}
