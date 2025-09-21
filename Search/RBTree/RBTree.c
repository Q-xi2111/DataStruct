#include "stdio.h"
#include "stdlib.h"
#include "RBTree.h"
#include "stdbool.h"

RBTree *createRBTree(){
    RBTree *tree=malloc(sizeof(RBTree));
    tree->root=NULL;                        //注意tree->root是一个指针,存储了第一个结点的地址
    tree->capacity=0;
    return tree;
}

//释放tree的结点
static void releaseRBnodes(RBTree *tree,RBnode *node){
    if(node!=NULL){
        //采用递归
        releaseRBnodes(tree,node->left);            //先释放左节点
        releaseRBnodes(tree,node->right);           //再释放右节点
        //最后释放自身
         printf("free node %d, capacity before = %d\n", node->data, tree->capacity);
        tree->capacity--;
        free(node);
     
    }
}

void releaseRBTree(RBTree *tree){
    releaseRBnodes(tree,tree->root);
    printf("After release still has %d nodes\n",tree->capacity);        //验证是否释放完毕
    free(tree);                                                         //最后释放树        
}


static RBnode * create_new_rbnode(keydata data){
    RBnode *node=malloc(sizeof(RBnode));
    if(node==NULL)  return NULL;
    node->data=data;
    node->color=RED;
    node->left=node->right=node->parent=NULL;
    return node;
}

//这是左旋，注意node为旋转点
static void Rotate_left(RBTree *tree,RBnode *node){
    if (node == NULL || node->right == NULL) return;
    RBnode *parent=node->parent;                    //找到node父节点
    RBnode *target=node->right;
    //第一步先把target的左子树挂到node右边下面
    if(target->left){
        target->left->parent=node;                  //更新target左节点的父节点(前提是left存在)，但此时target仍然指向left
    }
    node->right=target->left;                       //更新node的右节点
    //第二步将target的左节点更新为node
    target->left=node;                              //修改target的left
    node->parent=target;                        
    if(parent==NULL){
        //如果要旋转的点为根结点
           tree->root=target;                       //此时完成根节点为旋点的情况
           return;
    }
    //其它情况,更新parent的子节点
    target->parent=parent;
    if(node==parent->left){                         //注意node的地址始终没有变过
        parent->left=target;
    }else{
        parent->right=target;
    }
}

//接下来是右旋的情况,node为旋转点
static void Rotate_right(RBTree *tree,RBnode *node){
    //整体步骤与左旋类似
    if(node==NULL || node->left ==NULL) return;
    RBnode *parent=node->parent;
    RBnode *target=node->left;
    //将target的右子树挂到node的左边
    if(target->right){
        target->right->parent=node;
    }
    node->left=target->right;
    //更新node
    target->right=node;
    node->parent=target;
    if(parent==NULL){
        tree->root=target;
        return;
    }
    target->parent=parent;
    if(node==parent->left){
        parent->left=target;                    
    }else{
        parent->right=target;
    }

}

enum Direction{right,left};

//在完成fix_RBtree之前，左旋右旋是必不可少的操作
/*
    *@有6种情况，其核心满足两点：红红不相接，黑高不变
    *@1.如果父节点为黑色，不进行操作
    *@2.父节点，叔叔结点均为红，此时只需要将父节点和叔叔结点变为黑色，祖父结点变为红色，然后将祖父结点作为讨论的对象进行递归操作
    *@3.LL情况，即父节点位于祖父结点的左结点(父节点为红色)，叔叔结点为黑色，此时将父节点变为黑色祖父结点变为红色，
    然后将祖父结点右旋（相当于补偿了叔叔结点祖父结点变为红色时黑高减小）
    *@4.LR情况，先左旋父节点，然后跟2同理(注意此时父节点相当于新插入的结点)
    *@5.RR情况，父节点变为黑色，祖父节点变为红色。然后将祖父结点左旋
    *@6.RL情况，道理类似，先右旋然后左旋
    *@注意：node为新插入的结点
*/
static void fix_RBtree(RBTree *tree,RBnode *node){
    //第一步找到叔叔结点先找到叔叔结点
    RBnode *parent=node->parent;
    if(parent==NULL){           //没有父节点，说明了此时node为根结点
        node->color=BLACK;
        return;
    }
    if(parent->color==BLACK){                 //对应情况1,之后就不需要判断父节点的颜色了
        return;                                 
    }
    RBnode * grandp=parent->parent;                 //此时不必要担心grandp是否存在的问题，因为之前已经经过两次判断了
    if(grandp==NULL){
        return;                                     //在加一道保险，如果grandp==NULL,直接返回
    }
    RBnode *uncle_node;
    int Is_Red=1;
    enum Direction direction;                       //计入父节点所在的位置
    if(grandp->left==node->parent){
        uncle_node=grandp->right;
        direction=left;
    }else{
        uncle_node=grandp->left;
        direction=right;
    }
    //第二步判断叔叔结点的红黑值
    if(uncle_node==NULL || uncle_node->color==BLACK){
        Is_Red=0;               //0表示为黑
    }
    if(Is_Red){                                     //对应情况2,叔叔结点为红色
        parent->color=BLACK;
        uncle_node->color=BLACK;
        grandp->color=RED;
        fix_RBtree(tree,grandp);                    //重新处理grandp
    }else{                                          //接下来处理叔叔结点为黑色的情况
        //1.LL,LR
        grandp->color=RED;                          //接下来4种情况，grandp都要变为红色
        if(direction==left){
            if(node==parent->left){                 //处理LL的情况
                parent->color=BLACK;
                Rotate_right(tree,grandp);
            }else{                                  //处理LR的情况
                Rotate_left(tree,parent);
                Rotate_right(tree,grandp);
                node->color=BLACK;
            }
        }else{                                              
            if(node==parent->right){                //RR的情况
                parent->color=BLACK;
                Rotate_left(tree,grandp);
            }else{
                Rotate_right(tree,parent);
                Rotate_left(tree,grandp);
                node->color=BLACK;
            }
        }
    }                
    //最后一定要确保根结点为黑色
    tree->root->color=BLACK;
}

/*
    *@下面分解插入操作
    *@1.先构建二叉线索树，每次新插入的结点都是红色
    *@2.进行更新，第二部是关键所在
    *@注意，如果data在树中已经存在，不进行插入
*/
void insertRBTree(RBTree *tree,keydata data){
    //第一步常见一个结点
    RBnode *node=create_new_rbnode(data);
    if(tree->root==NULL){
        tree->root=node;                //考虑根结点不存在的情况 
        tree->capacity++;   
        return;
    }
    //第二步将node放到树中去,采用双指针进行插入
    RBnode *cur=tree->root;
    RBnode *pre=NULL;
    while(cur!=NULL){
        pre=cur;
        if(cur->data<data){
            cur=cur->right;
        }else if(cur->data>data){
            cur=cur->left;
        }else{
            free(node);
            return;
        }
    }
    //此时cur指向了空节点，pre指向了叶子结点，将node接到pre后面
    node->parent=pre;
    if(node->data>pre->data){
        pre->right=node;
    }else{
        pre->left=node;
    }
    //第三步更新
    fix_RBtree(tree,node);
    tree->capacity++;
}

/*
    *@key表示父节点
    *@dir表示方向，-1表示为左子树，1表示右子树
*/
static void printRBNode(RBnode *node, int key, int dir) {
    if (node) {
        if (dir == 0) {
            printf("%2d[B] is root\n", node->data);
        } else {
            printf("%2d[%c] is %2d's %s\n", node->data, (node->color == RED) ? 'R' : 'B', key,
                (dir == 1)? "right child": "left child");
        }
        printRBNode(node->left, node->data, -1);
        printRBNode(node->right, node->data, 1);
    }
}

void printRBTree(const RBTree *tree) {
    if (!tree || !tree->root) {
        printf("Empty tree\n");
        return;
    }
    printRBNode(tree->root, tree->root->data, 0);
}

static RBnode *search_node(const RBTree *tree,keydata data){
    RBnode *node=tree->root;
    while(node && node->data!=data){                //找到结点并且返回结点地址，如果没有就返回空
        if(node->data>data){                        //node指向左子树
            node=node->left;
        }else if(node->data<data){
            node=node->right;
        }
    }
    return node;
}

static void DeleteFix(RBTree *tree,RBnode *node,RBnode *parent){
    //第一步,如果node传进来的是根节点，那么将node变为黑节点然后返回
    if(node!=NULL){
        if(node==tree->root || node->color==RED){
            node->color=BLACK;
            return;
        }
    }
    RBnode *brother;
    //之后进行判断了,注意替代节点为空节点或者为color==BLACK需要进行操作，如果为红直接染成黑色即可，这在第一步中完成了
    //还要注意的一点是，要删除target后面只会接一个红节点或者没有节点，所以一般node为NULL，当然也有可能为红节点
    //接下来直接判断，核心点在与兄弟节点为黑还是红
    /*
    已经知道了NULL为空，有没有可能删除节点的brother也为空？如果为空的话在删除target之前不可能存在这样的结构
    即便存在我们已经进入到了Fix，说明真实删除节点为黑节点，那么他的兄弟节点不可能为NULL，这是要思考的一个点
    */
    bool Isleft=parent->right==node;                     //如果为真则为左节点
    bool IsLL,IsRR,IsBlack;                              //black为真就要处理两个子节点都为黑的情况,还要关系兄弟节点的子节点存不存在
    brother=Isleft?parent->left:parent->right;
    //接下来还要判断节点是否存在的问题,
    RBnode *brother_left=brother->left;
    RBnode *brother_right=brother->right;
    
    IsBlack=((brother_left==NULL || brother_left->color==BLACK) && (brother_right==NULL || brother_right->color==BLACK));
    if(Isleft){                                             //如果IsBlack为真，那么Isleft也不重要了                    
        IsLL=(brother_left==NULL || brother_left->color==BLACK)?false:true;          //为真就是LL，否则为LR
    }else{
        IsRR=(brother_right==NULL || brother->right->color==BLACK)?false:true;
    }
    if(brother->color==BLACK){                          //处理兄弟节点为黑的情况
        if(IsBlack){                                    //处理双黑的情况
            brother->color=RED;                         //此时将矛盾上升到上一级节点
            DeleteFix(tree,parent,parent->parent);      //此时parent->parent不需要单向为空，如果指向根节点，此时只有节点，且全为空，不存在这样的结构
        }else if(Isleft){                               //如果不是双黑，那么就有红色节点存在
            if(IsLL){                                   //处理左左的情况
                brother->left->color=brother->color;
                brother->color=parent->color;
                parent->color=BLACK;
            }else{                                      //不是双黑，左节点又是黑色，那么此时处理LR的情况
                brother->right->color=parent->color;
                //之后左旋brother
                Rotate_left(tree,brother);
                parent->color=BLACK;
                Rotate_right(tree,parent);
            }
        }else{                                          //此时处理右边的情况
            if(IsRR){
                brother->right->color=brother->color;
                brother->color=parent->color;
                parent->color=BLACK;
                Rotate_left(tree,parent); 
            }else{                                      //处理RL
                brother->left->color=parent->color;
                Rotate_right(tree,brother);
                parent->color=BLACK;
                Rotate_left(tree,parent);
            }
        }
    }else{                                              //处理兄弟节点为红的情况
        brother->color=BLACK;
        parent->color=RED;
        if(IsLL){
            Rotate_right(tree,parent);
        }else{
            Rotate_left(tree,parent);
        }
        DeleteFix(tree,node,parent);                    //重新进行处理
    }
}

static void Deletenode(RBTree *tree,RBnode *node){
    //找到要删除的结点的父结点，兄弟结点，方便后续更新树，这里要判断node的度大小
    RBnode *target;
    int Ischange=0;                                 //如果Ischange为1，则说明替换了要删除的点，改变原来node的值
    if(node->left==NULL || node->right==NULL){
        target=node;                                //度不是2，则要删除的节点为node
    }else{
        //此时寻找前驱节点作为替死鬼
        RBnode * pre=node->left;
        Ischange=1;
        while(pre){
            target=pre;
            pre=pre->right;
        }
    }
    if(Ischange){   
        node->data=target->data;                                //进行赋值进行调换,只需要调换值就可以了
    }
    //找到要删除节点的父节点，子节点
    RBnode *parent=target->parent;                               //注意，此时target的度只为0或者1
    RBnode *exchange_node;                                       //exchange_node为顶替target的节点，后面进行结构调整是作为双黑点
    //在红黑树中我们删除一个节点会改变结构，我们先假设要删除该元素进行调整，调整完之后直接进行删除,注意我们要删除的节点一般度为0
    //接下来找到替换target的节点
    if(target->left){
        exchange_node=target->left;
    }else{
        exchange_node=target->right;                            //此时exchange_node可能为NULL
    }
    //更新父节点
    if(parent==NULL){                                            //target为根节点,此时target的度为0或者1,如果删除，则后继节点变为根节点
        tree->root=exchange_node;
    }else{ 
        if(parent->left==target){
            parent->left=exchange_node;
        }else{
            parent->right=exchange_node;
        }
    }
    if(exchange_node){
        exchange_node->parent=parent;
    }
    //判断target是否为黑节点
    if(target->color==BLACK){
        DeleteFix(tree,exchange_node,parent);                   //进行结构的调整
    }
    tree->capacity--;
    free(target);                                               //最后进行释放
}

void RBTree_Deletenode(RBTree *tree,keydata data){
    //第一步是要找到要删除的结点
    RBnode *node=search_node(tree,data);
    if(node==NULL){
        return;
    }
    //第二部统一接口
    Deletenode(tree,node);
}