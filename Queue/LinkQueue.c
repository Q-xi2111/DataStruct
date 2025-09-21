#include "LinkQueue.h"
#include "stdio.h"
#include "stdlib.h"

Queuehead *create_link_queue(){
    Queuehead *Head=malloc(sizeof(Queuehead));
    if(Head==NULL){
        fprintf(stderr,"Queuehead create is failed\n");
        return NULL;
    }
    Head->head=Head->rear=NULL;
    Head->num=0;
    return Head;
}

int add_Link_queue(Queuehead *Head,Element val){
    //先创建节点
    Queue_node *newnode=malloc(sizeof(Queue_node));
    if(newnode==NULL){
        fprintf(stderr,"Newnode create is failed\n");
        return -1;
    }
    newnode->next=NULL;
    newnode->val=val;
    //考虑为空的情况下
    if(Head->head==NULL){
        Head->head=Head->rear=newnode;
    }else{
        Head->rear->next=newnode;
        Head->rear=newnode;
    }
    Head->num++;
    return 0;
}

int del_LInk_queue(Queuehead *Head,Element *e){
    if(Head->head==NULL){
        fprintf(stderr,"Queue is empty\n");
        return -1;
    }
    //考虑如果只有一个节点存在
    if(Head->head==Head->rear){
        *e=Head->head->val;
        free(Head->head);
        Head->head=Head->rear=NULL;
        Head->num--;
        return 0;
    }
    Queue_node *temp=Head->head;
    *e=Head->head->val;
    Head->head=Head->head->next;
    free(temp);
    Head->num--;
    return 0;
}

void destroy_queue(Queuehead *Head){
    if(Head){
        while(Head->head){   //直到head指向空
            Queue_node *temp=Head->head;
            Head->head=Head->head->next;
            free(temp);
            Head->num--;
        }
        printf("Still has %d element in Queue",Head->num);
    }
    Head->head=Head->rear=NULL;
    free(Head);
}

