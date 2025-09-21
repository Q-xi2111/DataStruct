#ifndef __LINKSTACK_H__
#define __LINKSTACK_H__

typedef int Element_t;
typedef struct node{
    struct node *next;
    Element_t val;
}Node;

typedef struct 
{
    Node *top;      //指向栈顶
    int capacity;
}Stack_Link;

//create and release
Stack_Link *creat_stack();
void release_Stack(Stack_Link *stack);
//pop与push
int pop_Stack(Stack_Link *stack,Element_t *e);
int push_Stack(Stack_Link *stack,Element_t val);

#endif