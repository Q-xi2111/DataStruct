#ifndef __LINKQUEUE_H__
#define __LINKQUEUE_H__

#include "common.h"
typedef struct _node{
    Element val;
    struct _node *next;
}Queue_node;

typedef struct {
    Queue_node *head;
    Queue_node *rear;
    int num;
}Queuehead;

Queuehead *create_link_queue();
int add_Link_queue(Queuehead *Head,Element val);
int del_LInk_queue(Queuehead *Head,Element *e);
void destroy_queue(Queuehead *Head);

#endif
