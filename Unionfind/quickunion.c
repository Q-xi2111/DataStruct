#include "stdio.h"
#include "stdlib.h"
#include "quickunion.h"
#include "common.h"

QuickUnion_set * create_Quickunion_set(int n){
    QuickUnion_set * QUset=malloc(sizeof(QuickUnion_set));
    QUset->data=malloc(sizeof(ELement)*n);
    QUset->parent=malloc(sizeof(int)*n);
    QUset->size=malloc(sizeof(int)*n);
    QUset->n=n;
} 

void release_Quickunion_set(QuickUnion_set * QUset){
    if(QUset){
        if(QUset->data)
            free(QUset->data);
        if(QUset->parent)
            free(QUset->parent);
        if(QUset->size)
            free(QUset->size);
        free(QUset);
    }
}

void init_Quickunion_set(QuickUnion_set * QUset,ELement * data,int n){
    if(QUset){
        for(int i=0;i<n;i++){
            QUset->data[i]=data[i];
            QUset->parent[i]=i;
            QUset->size[i]=1;
        }
    }
}

static int find_Index(QuickUnion_set *QUset,ELement a){
    for(int i=0;i<QUset->n;i++){
        if(QUset->data[i]==a)
            return i;
    }
    return -1;
}

//下面开始压栈和出栈操作
//stack是头节点
static SetNode *push_index_node(SetNode *stack,int index){
    SetNode *newnode=malloc(sizeof(SetNode));
    newnode->Index=index;
    newnode->next=stack;
    return newnode;    
}

static SetNode *pop_index_node(SetNode *stack,int * index ){
    SetNode *tmp=stack;
    *index=tmp->Index;      //放入变量承接当前结点的值
    stack=stack->next;
    free(tmp);
    return stack;
}

//实现寻找根节点,并且同时实现压缩parent树
static int find_root_index(QuickUnion_set *QUset,ELement a){
    int aIndex=find_Index(QUset,a);
    if(aIndex==-1){
        return -1;
    }
    //如果存在aIndex，则其parent一定存在
    SetNode *tmp=NULL;
    while(QUset->parent[aIndex]!=aIndex){
        //先存入栈当中
        tmp=push_index_node(tmp,aIndex);
        aIndex=QUset->parent[aIndex];
    }
    //最后的到的aIndex即为根节点,现在出栈来压缩
    int index;
    while(tmp){
        tmp=pop_index_node(tmp,&index);
        QUset->parent[index]=aIndex;
    }
    return aIndex;
}


int isSameQU(QuickUnion_set *QUset,ELement a,ELement b){
    int aRoot=find_root_index(QUset,a);
    int bRoot=find_root_index(QUset,b);
    printf("aRoot:%d bRoot:%d\n",aRoot,bRoot);                      //打印调试
    if(aRoot==-1 || bRoot ==-1){
        return 0;
    }
    return aRoot==bRoot;
}

void QU_union(QuickUnion_set *QUset,ELement a,ELement b){
    int aRoot=find_root_index(QUset,a);
    int bRoot=find_root_index(QUset,b);
    if(aRoot==-1 || bRoot ==-1){
        return ;
    }
    if(aRoot!=bRoot){
        //接下来的到跟根节点的size
        int aSize=QUset->size[aRoot];
        int bSize=QUset->size[bRoot];
        if(aSize>bSize){
            QUset->parent[bRoot]=aRoot; //节点少的树指向节点多的树
            QUset->size[aRoot]+=bSize;
        }else{
            QUset->parent[aRoot]=bRoot; 
            QUset->size[bRoot]+=aSize;
        }
    }
}