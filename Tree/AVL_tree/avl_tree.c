#include "stdio.h"
#include "stdlib.h"
#include "avl_tree.h"

avl_tree *createavl_tree(){
    avl_tree * tree=malloc(sizeof(avl_tree));
    if(tree==NULL){
        fprintf(stderr,"malloc space is failed");
        return NULL;
    }
    tree->root=NULL;
    tree->count=0;
    return tree;
}

static void releaseavl_tree_base(avl_tree *tree,avl_node *node){
    if(node==NULL){
        return;
    }
    //先删左节点，再删除右节点
    releaseavl_tree_base(tree,node->left);
    releaseavl_tree_base(tree,node->right);
    free(node);
    tree->count--;
}

void releaseavl_tree(avl_tree *tree){
    releaseavl_tree_base(tree,tree->root);
    printf("still has %d nodes",tree->count);
    free(tree);
}

void visitavl_node(const avl_node *node){
    if (node) {
		printf("\t<%d:%d>", node->val, node->height);
	}
}

//中序遍历
static void inOrderval_tree_base(avl_node *node){
    if(node){
        inOrderval_tree_base(node->left);
        visitavl_node(node);
        inOrderval_tree_base(node->right);          //遍历完左节点，然后遍历右节点
    }
}

void inOrderavl_tree(avl_tree *tree){
    if(tree){
        inOrderval_tree_base(tree->root);
    }
}

void heightavl_tree(avl_tree *tree){
    if(tree->root)
        printf("tree height is %d\n",tree->root->height);
    
}

static int height_max(int a,int b){
    return (a>b)?a:b;
}

//该函数用于返回node节点的高度
static int h(avl_node *node){
    if(node==NULL)
        return 0;
    return node->height;                //否则返回node的高度
}


static avl_node * left_rotate(avl_node *node){
    //如果是左旋，那么要返回旋转点的右节点，此时旋转点的右节点更新为原来旋转点的右节点的左子树
    avl_node *tmp=node->right;          //tmp为要返回的节点
    node->right=tmp->left;              //更新node节点
    tmp->left=node;                     //此时完成了旋转操作
    //之后要更新节点的高度,注意要先跟新node的高度，因为node此时作为了tmp的节点
    node->height=height_max(h(node->left),h(node->right))+1;
    tmp->height=height_max(h(tmp->left),h(tmp->right))+1;
    return tmp;             //返回更新后的节点
}

//此时是右旋
static avl_node * right_rotate(avl_node * node){
    avl_node *tmp=node->left;       //主角是左节点
    node->left=tmp->right;
    tmp->right=node;
    node->height=height_max(h(node->left),h(node->right))+1;
    tmp->height=height_max(h(tmp->left),h(tmp->right))+1;
    return tmp;
}

static int get_balance(avl_node * node){
    if(node==NULL)
        return 0;
    return h(node->left) - h(node->right);
}

static avl_node * create_avl_node(Element e){
    avl_node *tmp=malloc(sizeof(avl_node));
    if(tmp){
        tmp->height=1;
        tmp->left=tmp->right=NULL;
        tmp->val=e;
    }else{
        fprintf(stderr,"create node is failed\n");
        return NULL;
    }
    return tmp;
}

static avl_node * insertavl_tree_base(avl_tree *tree,avl_node * node,Element data){
    //先进行结点的插入操作
    if(node==NULL){
        tree->count++;
        return create_avl_node(data);
    }
    if(node->val>data){
        //此时要插入到node的左结点了
        node->left=insertavl_tree_base(tree,node->left,data);
    }else if(node->val<data){
        node->right=insertavl_tree_base(tree,node->right,data);
    }else{
        return node;                //此时相等，忽略
    }
    //每次插入新的结点，之前的树都是完整的，当我某次插入时导致树失去平衡，此时就需要找到失去平衡的点，并且改变要返回的点
    //如果没有失衡，返回原来结点即可
    /*
    static int get_balance(avl_node * node){
    return node->left->height - node->right->height;
}
    */
    int flag=get_balance(node);
    if(flag>1){                                     //flag>1说明此时node->left比node->right要大的,说明e插入的是该节点的左边，此时是L,接下来就要判断是LL，还是LR了
        if(node->left->val<data){                   //说明此时是LR型的
            node->left=left_rotate(node->left);     //此时要进行左转,旋转点为node->left
        }
        //然后返回右转的值给上一结点
        return right_rotate(node);
    }
    else if(flag<-1){                               //此时为R型的
        if(node->right->val>data){                   //此时为RL型
            node->right=right_rotate(node->right);
        }
        return left_rotate(node);
    }
    //如果没有失衡，直接返回node
    node->height=height_max(h(node->left),h(node->right))+1;      //在每次中更新结点的高度
    return node;
}

//主要是实现insert的功能
void insertavl_tree(avl_tree *tree, Element data){
    if(tree){
        tree->root=insertavl_tree_base(tree,tree->root,data);
    }
}

static avl_node * find_next_node(avl_node * node){
    avl_node *tmp=node->right;
    while( tmp->left){
        tmp=tmp->left;
    }
    return tmp;
}

static avl_node * delete_node(avl_tree * tree, avl_node * node,Element data){
    //第一步是要找到对应的结点并且删除
    if(node==NULL){
        fprintf(stderr,"Not such node exsit");
        return NULL;    //node为空，返回
    }
    if(node->val<data){
        //小于data往右边走
        node->right=delete_node(tree,node->right,data);
    }else if(node->val>data){
        node->left=delete_node(tree,node->left,data);
    }else{                          //此时相等
        avl_node *tmp=NULL;         //定义中间结点
        if(node->left==NULL || node->right==NULL){
            //此时node的结点度为1或者0
            tmp=node->left?node->left:node->right;
            if(tmp==NULL){          //说明此时结点的度为0
                tree->count--;
                free(node);
                return NULL;
            }
            //处理结点度为1的情况
            node->val=tmp->val;
            node->left=tmp->left;
            node->right=tmp->right;
            tree->count--;
            free(tmp);
        }else{
            //此时处理结点为2的情况，找后继节点,在node最右子树的最左节点,等效删除后继节点
            tmp=find_next_node(node);       //找到后继节点
            node->val=tmp->val;             //替换之后要删除tmp节点，此时tmp节点是度为0的节点，此时node没有
            node->right=delete_node(tree,node->right,tmp->val);
        }
    }
    //此时node还没有返回，要在删除节点之后再处理node的平衡问题
    //1.先更新节点高度
    node->height=height_max(h(node->left),h(node->right))+1;
    //2.处理不平衡问题
    int balance= get_balance(node);
    if(balance>1){
        //说明此时是LL或者LR
        if(get_balance(node->left)<0)       //说明右子树大，左旋
            node->left=left_rotate(node->left);
        return right_rotate(node);          //返回右旋
    }else if(balance<-1){                   //此时为RR,或者RL
        if(get_balance(node->right)>0)
            node->right=right_rotate(node->right);
        return left_rotate(node);
    }
    return node;

}

void delete_avltree_node(avl_tree *tree,Element data){
    tree->root=delete_node(tree,tree->root,data);
    printf("after delete one node,still have %d nodes",tree->count);
}
