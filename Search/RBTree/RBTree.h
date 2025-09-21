#ifndef __RBTREE_H__
#define __RBTREE_H__

enum RBcolor{RED,BLACK};
typedef int keydata;

typedef struct _rb_node {
    char color;                     //结点的颜色
    keydata data;                   //关键元素,用于排序
    struct _rb_node *left;          //每个结点具有指向父节点，左节点，右节点的指针
    struct _rb_node *right;
    struct _rb_node *parent;
}RBnode;

typedef struct {
    RBnode *root;                   //指向根结点
    int capacity;                   //存储结点数量
}RBTree;

RBTree *createRBTree();
void releaseRBTree(RBTree *tree);

void insertRBTree(RBTree *tree,keydata data);
void printRBTree(const RBTree *tree);

//data为说要删除元素的值
void RBTree_Deletenode(RBTree *tree,keydata data);
void RBTree_Deletenode(RBTree *tree,keydata data);

#endif