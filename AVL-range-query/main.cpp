//wrote this out in pt1 first on accident, re-typed out here
#include <iostream>
#include <fstream>
#include <string> // these 3 copy pasted from pt 1
#include <algorithm>
using namespace std;
struct Node {
	string key;
	Node* left;
	Node* right; 
	int height;
	int size;
	Node(const string& k) : key(k), left(nullptr), right(nullptr), height(1), size(1) {}
};

//helper functions
int getHeight(Node* n) { return n ? n->height : 0; }
int getSize(Node* n) { return n ? n->size : 0; }
void update(Node* n) {
	if(!n) return ;
	n->height = 1 + max(getHeight(n->left), getHeight(n->right));
	n->size = 1 + getSize(n->left) + getSize(n->right);
}
int getBalance(Node*n) { return getHeight(n->left) - getHeight(n->right); }

//rotation functions
Node* rotateRight(Node* y) {
	Node* x = y->left; Node* t = x->right;
	x->right = y;
	y->left = t;
	update(y); update(x);
	return x;
}
Node* rotateLeft(Node* x) {
	Node* y = x->right; Node* t = y->left;
	y->left = x;
	x->right = t;
	update(x); update(y);
	return y;
}

//AVL insertion and search
Node* insert(Node* root, const string& key) {
	if(!root) return new Node(key);
	if(key < root->key) root->left = insert(root->left, key);
	else if(key > root->key) root->right = insert(root->right, key);
	else return root;
	update(root);
	
	int balance = getBalance(root);
	if(balance > 1 && key < root->left->key) return rotateRight(root);
	if(balance < -1 && key > root->right->key) return rotateLeft(root);
	if(balance > 1 && key > root->left->key) { root->left = rotateLeft(root->left); return rotateRight(root);}
	if(balance < -1 && key < root->right->key) { root->right = rotateRight(root->right); return rotateLeft(root);}
	return root;
}

int lessCount(Node* root, const string& key) {
	if(!root) return 0;
	if(root->key < key) return 1+ getSize(root->left) + lessCount(root->right, key);
	else return lessCount(root->left, key);
}

int lessEqualCount(Node* root, const string& key) {
	if(!root) return 0; 
	if(root->key <= key) return 1 + getSize(root->left) + lessEqualCount(root->right, key);
	else return lessEqualCount(root->left, key);
}

int rangeCount(Node* root, const string& low, const string& high) {
	return lessEqualCount(root, high) - lessCount(root, low);
}

//main copy pasted from pt 1 (main.cpp)
int main(int argc, char* argv[]) {
	if(argc != 3) {
		cerr << "Usage: ./main input.txt output.txt\n";
		return 1; 
	}

	ifstream inFile(argv[1]);
	ofstream outFile(argv[2]);
	if(!inFile.is_open() || !outFile.is_open()) {
		cerr << "Error opening file\n";
		return 1;
	}
	

	Node* root = nullptr;
	char command; string s1, s2;
	while(inFile >> command) {
		if(command == 'i') {
			inFile >> s1;
			root = insert(root, s1);
		} else if(command == 'r') {
			inFile >> s1 >> s2;
			int result = rangeCount(root, s1, s2);
			outFile << result << "\n";
		}
	}
	return 0;
}