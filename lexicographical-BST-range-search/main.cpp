#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Node {
	string key;
	Node* left;
	Node* right;
	Node(const string& k) : key(k), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, const string& key) {
	if(root == nullptr) return new Node(key);
	if(key < root->key) root->left = insert(root->left, key);
	else if(key > root->key) root->right = insert(root->right, key);
	return root; 
}

int rangeCount(Node* root, const string& low, const string& high) {
	if(root == nullptr) return 0;
	int count = 0;
	if(low <= root->key && root->key <= high) count = 1;
	return count + rangeCount(root->left, low, high) + rangeCount(root->right, low, high);
}

int main(int argc, char* argv[]) {
	if(argc != 3) {
		cerr << "Usage: ./main input.txt output.txt\n";
		return 1; 
	}
	ifstream inFile(argv[1]);
	ofstream outFile(argv[2]);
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
