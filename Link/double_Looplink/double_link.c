#include "stdio.h"
#include "stdlib.h"
#include "double_link.h"


static void add_Node(Dhead *newnode,Dhead *prev,Dhead *next){
    next->prev=newnode;
    newnode->next=next;
    newnode->prev=prev;
    prev->next=newnode;
}

static void del_Node(Dhead *prev,Dhead *next){
    next->prev=prev;
    prev->next=next;
}

//初始化
void Init_double_link(Dhead *table){
    table->val=0;
    table->prev=table->next=table;
}
//头插法，尾插法
int insert_prev(Dhead *table,Element_t val){
    Dnode *newnode=malloc(sizeof(Dnode));
    if(newnode==NULL)
        return -1;
    newnode->val=val;
    add_Node(newnode,table,table->next);
    table->val++;
    return 0;
}

int insert_next(Dhead *table,Element_t val){
    Dnode *newnode=malloc(sizeof(Dnode));
    if(newnode==NULL)
        return -1;
    newnode->val=val;
    add_Node(newnode,table->prev,table);
    table->val++;
    return 0;
}
//删除操作
void del_Dnode(Dhead *table,Element_t val){
    //找到要删除的节点即可
    Dnode *find_node=table->next;
    while(find_node!=table && find_node->val!=val){
        find_node=find_node->next;
    }
    if(find_node->val==val){
        del_Node(find_node->prev,find_node->next);
        free(find_node);
        table->val--;
    }
    else
        printf("Not found %d element",val);
}
//show操作
void show_Dnode(Dhead *table){
    Dnode * tmp=table->next;
    while(tmp!=table){
        printf("%d\t",tmp->val);
        tmp=tmp->next;
    }
}
//释放
void release(Dhead *table){
    Dnode * del=table->next;    //定义到第一个节点
    Dnode * tmp; 
    while(del!=table){
        tmp=del->next;
        free(del);
        del=tmp;
        table->val--;
    }
    printf("still %d Nodes in double_link",table->val);
}