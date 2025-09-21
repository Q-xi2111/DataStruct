#include "stdio.h"
#include "stdlib.h"
#include "Linklist_header.h"

void Init_HeadList(HeadList *table){
    table->head=NULL;
    table->capacity=0;
}

int insert_head(HeadList *table,Element_t val){
    _node head;              //在栈区申请
    head.next=table->head;  //创造一个临时头节点，避免讨论table头指针的情况
    _node *new_node=(_node *)malloc(sizeof(_node));
    _node * temp=&head;//temp指向头节点
    if(new_node==NULL){
        printf("add error,not head exist");
        return -1;
    }
    new_node->val=val;
    new_node->next=temp->next;//指向第一个元素
    temp->next=new_node;//更新第一个节点
    ++table->capacity;
    //最后更新table
    table->head=head.next;
    return 0;
}

int destroy_Link(HeadList *table){
    _node head_;                     //头节点
    head_.next=table->head;          //指向第一个节点
    _node *head=&head_;              //指向头节点
    _node *temp;
    while(head->next){ 
        temp=head->next;//第一个节点，如果到了最后一个节点，head->next=NULL,
        head->next=temp->next;//将head指向第二节点
        free(temp);
        table->capacity--;
    }
    printf("header_node_count:%d",table->capacity);
    return 0;
}

void show_head(const HeadList *Head){
    _node head_;
    head_.next=Head->head;               //head指向的是第一个头节点，让head_.next指向第一个节点
    const _node *head=&head_;            //头节点
    while(head->next){                  //直到节点为空
        printf("%d ",head->next->val);
        head=head->next;
    }
    printf("\n");
}


int insert_Link(HeadList *table,int pos,Element_t val){
    _node head_;
    head_.next=table->head;     //定义头指针
    _node *p=&head_;            //指针指向头指针
    if(pos<0 || pos>table->capacity){
        fprintf(stderr,"insert is invalid");
        return -1;
    }
    //创建出辅助指针
    for(int i=0;i<pos;i++){
        //假如pos=1，辅助指针指向下标为0的位置，对于n下标，跳转n-1次，所以i<pos，i=0
        p=p->next;
    }
    _node *new_node=(_node *)malloc(sizeof(_node));
    if(new_node==NULL){
        printf("insert failed");
        return -1;
    }
    new_node->val=val;
    new_node->next=p->next;
    p->next=new_node;
    table->head=head_.next;      //更新，指向新的节点
    table->capacity++;
    return 0;
}