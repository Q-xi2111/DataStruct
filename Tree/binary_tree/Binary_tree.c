#include "stdio.h"
#include "stdlib.h"
#include "Binary_tree.h"
#include "arraystack.h"

Binary_tree * createBinary_tree(TreeNode * root){
    Binary_tree * tree=malloc(sizeof(Binary_tree));
    if(tree==NULL){
        fprintf(stderr,"Binary_tree creating is fail");
        return NULL;
    }
    if(root){
        tree->number=1;
        tree->root=root;
    }
    else{
        fprintf(stderr,"root_Node is NULL");
        free(tree);
        return NULL;
    }
    return tree;
}

TreeNode * createTreeNode(Element e){
    TreeNode * node=malloc(sizeof(TreeNode));
    if(node==NULL){
        fprintf(stderr,"TreeNode creating is fail");
        return NULL;
    }
    node->val=e;
    node->left=node->right=NULL;
    return node;
}

void InsertBinary_tree(Binary_tree * tree,TreeNode * parent,TreeNode *left,TreeNode * right){
    if(tree && parent){
        parent->left=left;
        parent->right=right;
    }
    if(right)
        tree->number++;
    if(left)
        tree->number++;
}


static void preOrderBtree_Base(TreeNode *node){
    if(node==NULL)
        return ;
    visitTreeNode(node);
    preOrderBtree_Base(node->left);
    preOrderBtree_Base(node->right);
}

static void inOrderBtree_Base(TreeNode *node){
    if(node==NULL)
        return ;
    inOrderBtree_Base(node->left);
    visitTreeNode(node);
    inOrderBtree_Base(node->right);
}

static void postOrderBtree_Base(TreeNode *node){
    if(node==NULL)
        return ;
    postOrderBtree_Base(node->left);
    postOrderBtree_Base(node->right);
    visitTreeNode(node);
}

void preOrderBtree(const Binary_tree *tree){
    preOrderBtree_Base(tree->root);
}

void inOrderBtree(const Binary_tree *tree){
    inOrderBtree_Base(tree->root);
}

void postOrderBtree(const Binary_tree *tree){
    postOrderBtree_Base(tree->root);
}

void visitTreeNode(TreeNode * tree){
    printf("\t%c",tree->val);
}


//实现广搜
void levelOrderBtree(const Binary_tree *tree){
    //使用循环队列，先放入根节点，然后取出
    //取出一个节点后往后放入这个节点的左节点和右节点，左节点先放入
#define MaxSize 8
    TreeNode *Queen[MaxSize];
    int head=0,rear=0;
    Queen[rear]=tree->root; //先放入头节点
    rear++;
    TreeNode * tempNode;
    while(head!=rear){       //当head与rear相等时，结束
        tempNode=Queen[head];
        visitTreeNode(tempNode);         //读取队列头部的内容
        head=(head+1)%MaxSize;
        if(tempNode->left){
            Queen[rear]=tempNode->left;
            rear=(rear+1)%MaxSize;
        }
        if(tempNode->right){
            Queen[rear]=tempNode->right;
            rear=(rear+1)%MaxSize;
        }
    }        
}
/*
//push与pop操作
void pushArrayStack(ArrayStack *stack,TreeElement val);
void popArrayStack(ArrayStack *stack);

//读取值
TreeElement getTopArrayStack(const ArrayStack* stack);
*/
//实现非循环遍历
void NoCursionpreOrderBtree(const Binary_tree *tree){
    //使用栈实现，先压入头节点，然后访问，如果有右分支先压右分支在压左分支
    ArrayStack temp;
    initArrayStack(&temp);
    TreeNode * tempNode;
    pushArrayStack(&temp,tree->root);
    while(!isempty(&temp)){
       tempNode=getTopArrayStack(&temp);
       visitTreeNode(tempNode);
       popArrayStack(&temp);
       if(tempNode->right)
            pushArrayStack(&temp,tempNode->right);
       if(tempNode->left)
            pushArrayStack(&temp,tempNode->left);
    }
}

void NoCursioninOrderBtree(const Binary_tree *tree){
    //中序遍历使用栈，先一直向左填入栈，如果终止，则读取栈头的结构
    //之后填入右节点，然后再次循环
    ArrayStack temp;
    initArrayStack(&temp);
    TreeNode *tempNode=tree->root->left;
    pushArrayStack(&temp,tree->root);
    while(!isempty(&temp) || tempNode){     //注意这里要加tempNode这个条件，因为回到头节点时，此时temp为空，不进入循环体，此时tempNode指向右树的第一个节点    
        if(tempNode){                       //之后如果存在左节点，则插入，如果没有则去栈顶的数据，并且插入右边的节点
            pushArrayStack(&temp,tempNode);
            tempNode=tempNode->left;
        } 
        else{
            tempNode=getTopArrayStack(&temp);
            visitTreeNode(tempNode);
            popArrayStack(&temp);   
            tempNode=tempNode->right;           //如果不存在右节点，则tempNode为空，继续读取值,如果一直为空，则一直读取，左树遍历完之后，就开始遍历右边了
        }
    }
}