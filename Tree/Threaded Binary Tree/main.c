#include "stdio.h"
#include "stdlib.h"
#include "ThreadBT.h"

ThreadeBTree * Init_tree(){
    BTNode *nodeA = createBTNode('A');
    BTNode *nodeB = createBTNode('B');
    BTNode *nodeC = createBTNode('C');
    BTNode *nodeD = createBTNode('D');
    BTNode *nodeE = createBTNode('E');
    BTNode *nodeF = createBTNode('F');
    BTNode *nodeG = createBTNode('G');
    BTNode *nodeH = createBTNode('H');
    BTNode *nodeK = createBTNode('K');
    ThreadeBTree *tree = createThreadedBTree(nodeA);
    insertThreadedBTree(tree, nodeA, nodeB, nodeE);
    insertThreadedBTree(tree, nodeB, NULL, nodeC);
    insertThreadedBTree(tree, nodeE, NULL, nodeF);
    insertThreadedBTree(tree, nodeC, nodeD, NULL);
    insertThreadedBTree(tree, nodeF, nodeG, NULL);
    insertThreadedBTree(tree, nodeG, nodeH, nodeK);
    return tree;
}

void test01(){
    ThreadeBTree *tree=Init_tree();
    inOrderTHreadingBTree(tree);         //实现中序线索化过程
    InOrderTBtree(tree);                 //实现遍历 
    releaseThreadedBtree(tree);
}

int main(){
    test01();
    return 0;
}