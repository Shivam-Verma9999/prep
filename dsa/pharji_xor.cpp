//https://codeforces.com/problemset/problem/948/D

#include <bits/stdc++.h>
using namespace std;

class Node{
    public :
        int freq;
        Node* children[2];

        Node(){
            freq = 0;
            children[0] = nullptr;
            children[1] = nullptr;
        }
};

class Trie{
    public :
        Node* root = nullptr;

        void insert(int n){
            Node* node = root;
            for(int i=30; i >=0; i--){
                int bit = (n & (1 << i)) ? 1 : 0;

                if(root == nullptr){
                    root = new Node();
                    node = root;
                }
                if(node->children[bit] == nullptr)
                    node->children[bit] = new Node();
                
                node->children[bit]->freq++;
                node = node->children[bit];
            }
        }

        int findFor(int n){
            Node* node =root;
            int res =0;
            
            for(int i=30; i>=0 && node != nullptr ; i--){
                int bit = (n & (1 << i)) ? 1 : 0;
                bit = (bit+1)%2;
                Node* _n = node->children[bit];
                if(_n != nullptr && _n->freq > 0 ){
                    res = (res << 1 ) | bit;
                }else {
                    _n = node->children[(bit+1)%2];
                    res = (res << 1) | (bit+1)%2;
                }
                node = _n;
            }

            return res;
        }

        void remove(int n){
            Node* node = root;
            for(int i=30; i>=0; i-- ){
                int bit = (n&(1 << i)) ? 1 : 0;
                node->children[bit]->freq--;
                node = node->children[bit];
            }
        }
};



int main(){
    int n;
    cin >> n;
    Trie trie;
    trie.insert(0);
    while(n--){
        char c;
        int num;
        cin >> c >> num;
        if(c == '+'){
            trie.insert(num);
        }else if( c == '-'){
            trie.remove(num);
        }else if (c == '?'){
            cout << (num ^ trie.findFor(num)) << endl;
        }
    }

}