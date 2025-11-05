#include "bits/stdc++.h"
#include <queue>

using namespace std;

streambuf *cinbuf;
streambuf *coutbuf;

ifstream in;
ofstream out;

void redirectStreamsToFiles(string inputFileName, string outputFileName) {
  in.open(inputFileName);
  if (!in) {
    cerr << "Failed to open input file\n";
    exit(1);
  }
  cinbuf = cin.rdbuf();  // Save old cin buffer
  cin.rdbuf(in.rdbuf()); // Redirect cin

  out.open(outputFileName);
  if (!out) {
    cerr << "Failed to open output file\n";
    exit(1);
  }
  coutbuf = cout.rdbuf();  // Save old cout buffer
  cout.rdbuf(out.rdbuf()); // Redirect cout
};

void resetStream() {
  cin.rdbuf(cinbuf);
  cout.rdbuf(coutbuf);

  in.close();
  out.close();
}

class Node {
public:
  int data;
  Node *left = nullptr;
  Node *right = nullptr;
  Node(int data) { this->data = data; }
};

void preorder(Node *root) {
  if (root != nullptr) {
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
  }
}

Node *insertInBst(Node *root, int val) {
  if (root == nullptr) {
    return new Node(val);
  } else {
    if (val <= root->data) {
      root->left = insertInBst(root->left, val);
    } else {
      root->right = insertInBst(root->right, val);
    }
    return root;
  }
}

int main() {
  redirectStreamsToFiles("input.txt", "output.txt");

  priority_queue<int, vector<int>> qpp;
  qpp.push(10);

  int size;
  cin >> size;
  vector<int> vec;
  for (int i = 0; i < size; i++) {
    int temp;
    cin >> temp;
    vec.push_back(temp);
  }

  Node *root = nullptr;

  for (auto a : vec) {
    root = insertInBst(root, a);
  }

  preorder(root);

  resetStream();
  return 0;
}
