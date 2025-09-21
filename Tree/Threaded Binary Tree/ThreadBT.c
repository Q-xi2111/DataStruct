#include "stdio.h"
#include "stdlib.h"
#include "ThreadBT.h"

//创建二叉树
ThreadeBTree *createThreadedBTree(BTNode *root){
    ThreadeBTree * tree=malloc(sizeof(ThreadeBTree));
    if(tree){
        tree->root=root;
        tree->count=0;
        if(root)
            tree->count++;
        return tree;
    }
    fprintf(stderr,"tree create is failed");
    return NULL;
}

BTNode * createBTNode(Element val){
    BTNode *node=malloc(sizeof(BTNode));
    if(node){
        node->data=val;
        node->left=node->right=NULL;
        node->Ltag=node->Rtag=0;
        return node;
    }
    fprintf(stderr,"TreeNode create is failed");
    return NULL;
}

static Element temp;
static void freeNode(ThreadeBTree *tree, BTNode *node){
    if(node){
        if(node->Ltag==0)
            freeNode(tree, node->left);     
        if(node->Rtag==0)
            freeNode(tree, node->right);
        temp=node->data;
        free(node);
        tree->count--;
        printf("After freeing %c node, count is: %d\n",temp,tree->count);         
    }
}


void releaseThreadedBtree(ThreadeBTree * tree){
    if(tree->root)
        printf("Tree has:%d node\n", tree->count);  // 打印剩余节点数
        freeNode(tree,tree->root);
    printf("\n%d", tree->count);  // 打印剩余节点数
    free(tree);
}


void insertThreadedBTree(ThreadeBTree *tree ,BTNode * parent,BTNode *left,BTNode *right){
    if(parent){
        parent->left=left;
        parent->right=right;
        if(left)
            tree->count++;
        if(right)
            tree->count++;
        return;
    }
    fprintf(stderr,"parent Node is NULL");
    return ;
}


//二叉树线索化实现，以及遍历
void visitTBNode(const BTNode *node){
    if(node){
        printf("%c\t",node->data);
    }
}

static  BTNode *pre=NULL;       //将pre设置为全局变量，这是一个要标记的量，不能随着作用域变化而消失

static void inOrderTBtree_threadingbase(BTNode *node){
    if(node==NULL)
        return ;
    inOrderTBtree_threadingbase(node->left);
    //中间的为当前节点
    BTNode *cur=node;
    if(!cur->left){      //如果不存在左节点
        cur->left=pre;
        cur->Ltag=1;
    } 
    if(pre && !pre->right){  //如果存在pre节点，且右节点为空，使得pre节点的右节点指向后继
        pre->right=cur;
        pre->Rtag=1;
    }
    pre=cur;        //进入下一轮
    inOrderTBtree_threadingbase(node->right);
}

void inOrderTHreadingBTree(ThreadeBTree *tree){             //实现中序线索化过程
   if(tree)
    inOrderTBtree_threadingbase(tree->root);
}         

void InOrderTBtree(ThreadeBTree *tree){             //实现遍历 
    //第一步找到第一个节点
    BTNode *node=tree->root;
    while(node){                                //这里使用while实现了非递归处理的效果
        while(node->Ltag==0){
            node=node->left;                    //此时找到了第一个首节点
        }
        visitTBNode(node);                      //读取第一个首节点
        while(node->Rtag && node->right){       //Rtag等于1说明右节点为线索节点，指向后继，之后一步步读取
            node=node->right;                   //找下一个后继
            visitTBNode(node);                  //读取
        }
        //跳出循环，此时将node指向新的节点，此时node为非线索化的节点了
        node=node->right;                       
    }
}              



