#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/core/utils/logger.hpp>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <Windows.h>
#include <math.h>
#include "colors.h"

using namespace std;
using namespace cv;

struct node {
	int value;
	bool color = true;
	node* parent = nullptr;
	node* left = nullptr;
	node* right = nullptr;

	node(int val) {
		value = val;
	}

	bool getUncleColor() {
		if (parent == parent->parent->left) {
			if (parent->parent->right == nullptr) {
				return false;
			}
			return parent->parent->right->color;
		}
		else {
			if (parent->parent->left == nullptr) {
				return false;
			}
			return parent->parent->left->color;
		}
	}

	node* getUncle() {
		if (parent->parent == nullptr) { return nullptr; }
		if (parent == parent->parent->left) {
			return parent->parent->right;
		}
		else {
			return parent->parent->left;
		}
	}
};

class Tree {
public:
	void setRoot(node* element) {
		root = element;
		root->color = false;
	}

	void addNode(node* element) {
		node* parent = root;
		while (true) {
			if (element->value == parent->value) {
				return;
			}

			if (element->value > parent->value) {
				if (parent->right == nullptr) {
					parent->right = element;
					element->parent = parent;
					break;
				}
				else {
					parent = parent->right;
				}
			}
			else if (element->value < parent->value) {
				if (parent->left == nullptr) {
					parent->left = element;
					element->parent = parent;
					break;
				}
				else {
					parent = parent->left;
				}
			}
		}
		checkParent(element);
	}

	node* getRoot() { return root; }

private:
	node* root;

	void checkParent(node* element) {
		while (element != root and element!=nullptr and element->color == true and element->parent->color == true)
		if ((element->color == true) and (element->parent->color == true)) {
			if (element->getUncle() != nullptr and element->getUncleColor() == true) {
				element->parent->color = false;
				element->getUncle()->color = false;
				element->parent->parent->color = true;
				element = element->parent->parent;
			}
			else {
				node* localRoot = element->parent->parent;
				node* newLocalRoot = element->parent;
				if (localRoot->left == newLocalRoot) { // правый поворот
					if (newLocalRoot->right == element) {
						element->left = newLocalRoot;
						element->parent = localRoot;
						newLocalRoot->right = nullptr;
						newLocalRoot->parent = element;
						newLocalRoot = element;
					}
					rightRotate(localRoot, newLocalRoot);
				}
				else { // левый поворот
					if (newLocalRoot->left == element) {
						element->right = newLocalRoot;
						element->parent = localRoot;
						newLocalRoot->left = nullptr;
						newLocalRoot->parent = element;
						newLocalRoot = element;
					}
					leftRotate(localRoot, newLocalRoot);
				}
				swap(newLocalRoot->color, localRoot->color);
				element = element->parent;
			}
			
		};
		root->color = false;
	}

	void rightRotate(node* localRoot, node* newLocalRoot) {
		localRoot->left = newLocalRoot->left;
		if (newLocalRoot->right != nullptr) {
			newLocalRoot->right->parent = localRoot;
		}
		newLocalRoot->parent = localRoot->parent;
		if (localRoot->parent == nullptr) {
			root = newLocalRoot;
		}
		else {
			if (localRoot == localRoot->parent->left) {
				localRoot->parent->left = newLocalRoot;
			}
			else {
				localRoot->parent->right = newLocalRoot;
			}
		}
		localRoot->left = nullptr;
		newLocalRoot->right = localRoot;
		localRoot->parent = newLocalRoot;
	}

	void leftRotate(node* localRoot, node* newLocalRoot) {
		localRoot->right = newLocalRoot->right;
		if (newLocalRoot->left != nullptr) {
			newLocalRoot->left->parent = localRoot;
		}
		newLocalRoot->parent = localRoot->parent;
		if (localRoot->parent == nullptr) {
			root = newLocalRoot;
		}
		else {
			if (localRoot == localRoot->parent->right) {
				localRoot->parent->right = newLocalRoot;
			}
			else {
				localRoot->parent->left = newLocalRoot;
			}
		}
		localRoot->right = nullptr;
		newLocalRoot->left = localRoot;
		localRoot->parent = newLocalRoot;
	}
};

string trimfnc(string str);
bool containNum(vector<int> spisok, int num);
vector<int> getUserInput();
vector<int> readFile(string name);
vector<int> readInput(string list);
bool checkLetter(string val);
void RBT(vector<int> numbers);
