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

class TrieNode {
    public:
        map<char, TrieNode*> children;
        int maxWeight= -1;

        TrieNode(){

        }
};

class Trie{
    public:
        TrieNode* root;
    
        Trie() {
            root = new TrieNode();
        }

        void insert(string s, int weight){
            TrieNode* node = root;
            for(int i=0; i < s.size(); i++){
                char c=  s[i];
                if(node->children.find(c) == node->children.end() ){
                    node->children[c] = new TrieNode();
                }
                node = node->children[c];
                node->maxWeight = max(node->maxWeight, weight);
            }
        }

        pair<string, int> findFor(string s ){
            TrieNode* node = root;
            string res = "";
            int matchinMaxWeight = -1;
            for(int i=0; i < s.size(); i++){
                char c = s[i];
                if(node->children.find(c) == node->children.end()){
                    // no match found
                    return {"",-1};
                }
                node = node->children[c];
                matchinMaxWeight = node->maxWeight;
                res += c;
            }

            while( node != nullptr){
                TrieNode* curNode = node;
                for(auto key : node->children){
                    TrieNode* childNode = node->children[key.first];
                    if(childNode->maxWeight == matchinMaxWeight){
                        node = node->children[key.first];
                        res += key.first;
                        break;
                    }
                }
                // no string with matching max weight
                if(curNode == node) break;
            }

            return {res, matchinMaxWeight};

        }
};


int main(){
	redirectStreamsToFiles("input.txt", "output.txt");

    priority_queue<int, vector<int>, greater<int> > minP;
    // minP.swap()

	int wordCount, queries;
	cin >> wordCount >> queries;
	vector<string> vec;
    Trie* trie = new Trie();
    
	for(int i =0 ; i < wordCount; i++){
			string temp;
            int weight;
			cin >> temp >> weight;
			trie->insert(temp, weight);
	}

    while(queries--){
        string s;
        cin >> s;
        pair<string, int> p = trie->findFor(s);
        cout <<" string: " << p.first << " with weight: " << p.second << endl;
    }


	resetStream();
	return 0;
}
