#include "stdio.h"
#include "stdlib.h"
#include "BTsearch.h"

BSTree *createBSTree(const char *name){
    BSTree *tree =malloc(sizeof(BSTree));
    if(tree){
        tree->name=name;
        tree->root=NULL;
        tree->count=0;
        return tree;
    }
    else{
        fprintf(stderr,"tree create is failed");
        return NULL;
    }
}

//释放也是递归释放
static void releasebase(BSTree *tree,BSNode *node){
    //最基本的情况是遇到空节点，返回
    if(node==NULL){
        return ;
    }
    releasebase(tree,node->left);
    releasebase(tree,node->right);
    free(node);     //返回左右节点后，返回自身
    tree->count--;
    printf("\nAfter free one node ,still has %d nodes",tree->count);
}

void releaseBSTree(BSTree *tree){
    releasebase(tree,tree->root);   
    printf("\nstill has %d node",tree->count); 
}


static BSNode * create_node(Element e){
    BSNode *node =malloc(sizeof(BSNode));
    if(node){
        node->data=e;
        node->left=node->right=NULL;
    }
    else{
        fprintf(stderr,"BTNode create is failed");
    }
}

static BSNode * insertBSTree_Base(BSTree *tree,BSNode *node,Element e){
    if(node==NULL){
        //当node==NULL,说明找到了要插入的点,此时创建节点
        tree->count++;  //每生成一次，node值++
        return create_node(e);
    }
    if(e<node->data){       //当值小于当前节点时，查找左节点
        node->left=insertBSTree_Base(tree,node->left,e);
    }
    else if (e>node->data){
        node->right=insertBSTree_Base(tree,node->right,e);
    }                                                           //不考虑e已经存在的情况
    return node;                                                //每次都返回当前节点，在基本条件中有node->left(right),所以为了回溯
}

void insertBSTree(BSTree *tree, Element e){
    tree->root=insertBSTree_Base(tree,tree->root,e);     //如果一开始传入的是空，那么会生成node作为头节点，如果不为空。一开始的node为头节点，返回node保证结构的完整性
    
}

void visitBSNode(const BSNode *node){
    printf("\t%d",node->data);
}

static void inOrderBSTree_base(const BSNode *node){
    if(node==NULL){
        return;
    }
    inOrderBSTree_base(node->left);      //先遍历左子树
    visitBSNode(node);                   //访问节点
    inOrderBSTree_base(node->right);     //遍历右子树
}

void inOrderBSTree(const BSTree *tree){
    inOrderBSTree_base(tree->root);
    printf("\n");
}

//寻找树的高度仍然用递归
static int heightBSTree_base(const BSNode *node){
    //判读最基本的情况，如果只有一个节点，left,right皆为空，此时返回的是++rightnum(先递增在返回),所以最基本的情况当node为空时，返回0
    if(node==NULL)
        return 0;
    int leftnum=heightBSTree_base(node->left);
    int rightnum=heightBSTree_base(node->right);   
    if(leftnum>rightnum){
        return ++leftnum; 
    }
    else 
        return ++rightnum;
}

void heightBSTree(const BSTree *tree){
    printf("height is %d\n",heightBSTree_base(tree->root));
}

BSNode *searchBSTree(const BSTree *tree, Element e){
    return NULL;
}


static BSNode * find_right_min_node(BSNode *root){
    BSNode *temp=root->right;
    while(temp->left)
        temp=temp->left;
    return temp;
}

static BSNode * deleteBSNode_base(BSTree *tree,BSNode *node,Element date){
    //基本情况，如果node为空返回
    if(node==NULL){
        return NULL;
    }
    //如果node->date<date,往右节点找
    if(node->data<date){
        node->right=deleteBSNode_base(tree,node->right,date);
    }
    else if(node->data>date){
        node->left=deleteBSNode_base(tree,node->left,date);
    }
    //最后是相等的情况,这里才有回溯的情况发生
    else{
        //判断度为一的情况,左节点为空
        BSNode *tmp=NULL;
        if(node->left==NULL){
            tmp=node->right;
            free(node);
            tree->count--;
            return tmp;
        }
        else if(node->right==NULL){
            tmp=node->left;
            free(node);
            tree->count--;
            return tmp;
        }
        //此时最麻烦的双节点出现了
        else{
            //找到后继的最小值,删掉该后继节点，此时后继节点无右节点,可以确定这个节点的度为0，或者为1
            tmp=find_right_min_node(node);
            node->data=tmp->data;
            deleteBSNode_base(tree,node->right,tmp->data);  //然后循环前两个过程，找到该单节点然后删除
            }
    }
    return node;    
}

//这里采用找后继节点的办法
void deleteBSNode(BSTree *tree,Element date){
    deleteBSNode_base(tree,tree->root,date);
}

static BSNode * delete_left_max(BSNode * node){
    BSNode *tmp=node;
    BSNode *p,*pre;
    //找寻node的左树的最大值
    node=node->left;
    while(node){
        p=node;
        node=node->right;       //找寻值最大的点
        if(node)
            pre=p;          //保存要删掉节点的前一节点
    }
    //此时找到了要找的点了,此时该节点为单节点，要删除该节点，要点是找到该节点的前一节点
    tmp->data=p->data;              //改变值
    BSNode * after=p->left;        //p为极右值，只剩下左节点
    free(p);
    pre->right=after;                //保存右节点
    return tmp;
}

void deleteBSNode_nocursion(BSTree *tree,Element data){
    //前面那个是删除后继节点，这个就删除前驱节点
    BSNode *cur=tree->root;
    BSNode *pre=NULL;
    while(cur){
        if(cur->data<data){
            //如果小了，就往右边找
            pre=cur;
            cur=cur->right;
        }
        else if(cur->data>data){
            pre=cur;
            cur=cur->left;
        }else{
            //此时找到了相等的值
            break;          //跳出循环
        }
    }
    if(cur==NULL){
        fprintf(stderr,"Not such node exsit");
        return;         //没找到对应的值
    }
    //接下来就要判断cur的度
    BSNode *tmp;
    if(cur->left==NULL){
        tmp=cur->right;
    }else if(cur->right==NULL){
        tmp=cur->left;  //保存左右节点
    }else{
        //此时度为2,要删除前驱节点，其中的关键是把前驱节点找出了，此时的前驱节点为cur子树的最大值
        cur=delete_left_max(cur);       //删除cur的前驱，并且更新节点的值
        tree->count--;
        return ;            //返回
    }
    //如果不是度为2的点，接下来释放
    if (pre) {
		if (cur->data < pre->data) {
			pre->left = tmp;
		} else {
			pre->right = tmp;
		}
	} else {                //pre不存在，说明要删除的是根节点
		tree->root = tmp;
	}
	free(cur);
	--tree->count;
}


//实现非递归创建搜索树
void insertBSTree_nocursion(BSTree * tree,Element e){
    //搞一个前后指针
    BSNode * node=create_node(e);
    BSNode * cur=tree->root;
    BSNode * pre=NULL;
    while(cur){
        if(e<cur->data){
            pre=cur;
            cur=cur->left;
        }
        else if(e >cur->data){
            pre=cur;
            cur=cur->right;
        }
        else
            return ;            //忽略相等的情况
    }
    if(pre==NULL){
        tree->root=node;
        tree->count++;
    }
    else{
        if(pre->data>e){
            pre->left=node;
            tree->count++;
        }
        else{
            pre->right=node;
            tree->count++;
        }
    }
}