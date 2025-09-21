#include "stdio.h"
#include "stdlib.h"
#include "Binary_tree.h"


/*Binary_tree * createBinary_tree(TreeNode * root);
TreeNode * createTreeNode(Element e);
void InsertBinary_tree(Binary_tree * tree,TreeNode * parent,TreeNode *right,TreeNode * left);*/

Binary_tree *initTree() {
    TreeNode *nodeA = createTreeNode('A');
    TreeNode *nodeB = createTreeNode('B');
    TreeNode *nodeC = createTreeNode('C');
    TreeNode *nodeD = createTreeNode('D');
    TreeNode *nodeE = createTreeNode('E');
    TreeNode *nodeF = createTreeNode('F');
    TreeNode *nodeG = createTreeNode('G');
    TreeNode *nodeH = createTreeNode('H');
    TreeNode *nodeK = createTreeNode('K');

    Binary_tree *tree = createBinary_tree(nodeA);
    InsertBinary_tree(tree, nodeA, nodeB, nodeE);
    InsertBinary_tree(tree, nodeB, NULL, nodeC);
    InsertBinary_tree(tree, nodeE, NULL, nodeF);
    InsertBinary_tree(tree, nodeC, nodeD, NULL);
    InsertBinary_tree(tree, nodeF, nodeG, NULL);
    InsertBinary_tree(tree, nodeG, nodeH, nodeK);
    return tree;
}

/*
    test01()执行循环遍历
*/
void test01(){
    Binary_tree * tree=initTree();
    printf("%d\n",tree->number);
    printf("preOrder:");
    preOrderBtree(tree);
    printf("\ninOrder:");
    inOrderBtree(tree);
    printf("\npostOrder:");
    postOrderBtree(tree);
}

/*
    test02()执行广度循环
*/
void test02(){
    Binary_tree *tree=initTree();
    printf("LevelOrder:");
    levelOrderBtree(tree);
}

/*
    test03()执行非循环遍历
*/
void test03(){
    Binary_tree * tree=initTree();
    printf("\nNoCursion_preOrder:");
    NoCursionpreOrderBtree(tree);
    printf("\nNoCursion_inOrder:");
    NoCursioninOrderBtree(tree);
}

int main(){
    test01();
    test03();
    return 0;
}