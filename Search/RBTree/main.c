#include "RBTree.h"
#include "stdio.h"
#include "stdlib.h"

int main() {
	int data[] = {55, 40, 65, 60, 75, 57, 63, 56};
	RBTree *rbTree = createRBTree();
	for (int i = 0; i < sizeof(data) / sizeof(data[0]); i++) {
		insertRBTree(rbTree, data[i]);
	}
	printRBTree(rbTree);
	RBTree_Deletenode(rbTree,65);
	RBTree_Deletenode(rbTree,75);
	RBTree_Deletenode(rbTree,55);
	printRBTree(rbTree);
	releaseRBTree(rbTree);

	return 0;
}