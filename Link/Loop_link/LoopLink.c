#include "stdio.h"
#include "stdlib.h"
#include "LoopLink.h"

void Init_Loop_Head(Loop_Head *table){
    table->head.next=table->rear=&table->head;      //指向头节点
    table->capacity=0;
}

int insert_Loop_head(Loop_Head *table,Element_H val){
    //头插法尾指针不要更新，前提是尾指针不指向头节点
    LoopNode *newnode=malloc(sizeof(LoopNode));
    if(newnode==NULL)
        return -1;
    LoopNode *temp=table->head.next ;        //指向头节点下一节点
    newnode->val=val;
    newnode->next=temp;
    table->head.next=newnode;                //更新头节点
    if(table->rear==&table->head){
        table->rear=newnode;
    }
    table->capacity++;
    return 0;
}

void show_Looplink(const Loop_Head *table){
    LoopNode *temp=table->head.next;        //指向头指针
    while(temp!=&table->head){    //不指向头节点
        printf("%d ",temp->val);
        temp=temp->next;
    }
    printf("\n");                                        
}

void destroy_Loop_link(Loop_Head *table){
    //保留头，删除后续的节点
    LoopNode*p=table->head.next;
    while(p!=&table->head){
        LoopNode *temp;
        temp=p;
        p=temp->next;
        free(temp);
        table->capacity--;
    }
    table->rear = &table->head;
    printf("still %d elements in LoopLink\n",table->capacity);
}

int insert_Loop_rear(Loop_Head *table,Element_H val){
    LoopNode *newnode=malloc(sizeof(LoopNode));
    if(newnode==NULL)
        return -1;
    //尾插法头节点不需要更新
    //如果一开始没有节点也不需要更新头节点，因为rear此时指向的是头节点
    newnode->val=val;
    newnode->next=table->rear->next;
    table->rear->next=newnode;
    table->rear=newnode;    //更新为节点
    table->capacity++;      //容量+1
    return 0;
}

int insert_Loop_anywhere(Loop_Head *table,int pos,Element_H val){
    //注意，pos是指插入下标，pos<=capacity-1,pos>=1,
    if(pos<0|| pos>table->capacity){
        printf("pos is invalid\n");
        return -1;
    }
    if(pos==0){
        int b=insert_Loop_head(table,val);      //插入成功返回1;
        if(b!=0)
            return -1;
        else
            return 0;
    }
    if(pos==table->capacity){
        int b=insert_Loop_rear(table,val);      //插入成功返回1;
        if(b!=0)
            return -1;
        else
            return 0;
    }
    //给出哨兵节点
    LoopNode head_;
    head_.next=table->head.next;     //指向第一个节点，此时head_为临时头节点
    LoopNode *head=&head_;            //指向头节点
    for(int i=0;i<pos;i++){           //假设pos=2，要插入第三个位置，i递增两次，到达下标为1的位置
        head=head->next;
    }
    //经过遍历，此时到了要插入的节点的前一个位置
    LoopNode *newnode=malloc(sizeof(LoopNode));
    if(newnode==NULL)
        return -1;
    newnode->val=val;
    newnode->next=head->next;
    head->next=newnode;
    table->capacity++;
    return 0;
}