#ifndef __BTSEARCH_H__
#define __BTSEARCH_H__
typedef int Element;
// 定义二叉搜索树的节点结构
typedef struct _bs_node {
	Element data;
	struct _bs_node *left;
	struct _bs_node *right;
} BSNode;

// 定义二叉搜索树的头节点
typedef struct {
	BSNode *root;
	int count;
	const char *name;
} BSTree;

BSTree *createBSTree(const char *name);
void releaseBSTree(BSTree *tree);

void insertBSTree(BSTree *tree, Element e);
void insertBSTree_nocursion(BSTree * tree,Element e);

void visitBSNode(const BSNode *node);
void inOrderBSTree(const BSTree *tree);
void deleteBSNode(BSTree *tree,Element date);
void deleteBSNode_nocursion(BSTree *tree,Element date);

void heightBSTree(const BSTree *tree);

BSNode *searchBSTree(const BSTree *tree, Element e);            //找到对应的节点,并返回

#endif

