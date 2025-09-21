#ifndef __ThreadBT_H__
#define __ThreadBT_H__

typedef char Element;
typedef struct treeNode {
    Element data;
    struct treeNode *left;
    struct treeNode *right;
    int Ltag;
    int Rtag;   //0表示没有线索化，指向右节点，1表示线索化完成，指向下一个节点
}BTNode;

typedef struct{
    BTNode *root;
    int count;  //用于计算节点数 
}ThreadeBTree;

//创建二叉树
ThreadeBTree *createThreadedBTree(BTNode *root);
BTNode * createBTNode(Element val);
void insertThreadedBTree(ThreadeBTree *tree ,BTNode * parent,BTNode *left,BTNode *right);
void releaseThreadedBtree(ThreadeBTree * tree);

//二叉树线索化实现，以及遍历
void visitTBNode(const BTNode *node);
void inOrderTHreadingBTree(ThreadeBTree *tree);         //实现中序线索化过程
void InOrderTBtree(ThreadeBTree *tree);                 //实现遍历 
#endif