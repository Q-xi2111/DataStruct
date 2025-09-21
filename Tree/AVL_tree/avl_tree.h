#ifndef __AVL_TREE_H__
#define __AVL_TREE_H__

typedef int Element;
//定义结构
typedef struct _avl_node{
    Element val;
    struct _avl_node * left;
    struct _avl_node * right;
    int height;             //记录树的高度
}avl_node;

typedef struct _avl_tree{   
    avl_node *root;
    int count;
}avl_tree;


avl_tree *createavl_tree();
void releaseavl_tree(avl_tree *tree);

void visitavl_node(const avl_node *node);
void inOrderavl_tree(avl_tree *tree);
void heightavl_tree(avl_tree *tree);

void insertavl_tree(avl_tree *tree, Element data);
void delete_avltree_node(avl_tree *tree,Element data);

#endif