#ifndef __BINATY_TREE_H__
#define __BINATY_TREE_H__

typedef char Element;

typedef struct _tree_node{
    Element val;
    struct _tree_node * right;
    struct _tree_node * left;
}TreeNode;

typedef struct {
    TreeNode * root;
    int number;
}Binary_tree;

Binary_tree * createBinary_tree(TreeNode * root);
TreeNode * createTreeNode(Element e);
void InsertBinary_tree(Binary_tree * tree,TreeNode * parent,TreeNode *right,TreeNode * left);

//递归遍历(深度搜索)
void visitTreeNode(TreeNode * tree);
void preOrderBtree(const Binary_tree *tree);
void inOrderBtree(const Binary_tree *tree);
void postOrderBtree(const Binary_tree *tree);
static void preOrderBtree_Base(TreeNode *node);
static void inOrderBtree_Base(TreeNode *node);
static void postOrderBtree_Base(TreeNode *node);

//下面实现广搜遍历
void levelOrderBtree(const Binary_tree *tree);

//非递归遍历(前序，中序)
void NoCursionpreOrderBtree(const Binary_tree *tree);
void NoCursioninOrderBtree(const Binary_tree *tree);
#endif