#include "stdio.h"
#include "stdlib.h"
#include "LinkStack.h"

Stack_Link *creat_stack(){
    Stack_Link *stack=malloc(sizeof(Stack_Link));
    stack->top=NULL;
    stack->capacity=0;
    return stack;
}

void release_Stack(Stack_Link *stack){
    if(stack){
        Node *stack_=stack->top;
        while(stack_){
            Node *temp=stack_;      //备份
            stack_=stack_->next;
            free(temp);
        }
        free(stack);        //把头指针也删除掉
    }
}
//pop与push
int pop_Stack(Stack_Link *stack,Element_t *e){
    Node *stack_=stack->top;        //指向第一个节点
    *e=stack_->val;
    stack->top=stack_->next;        //更新头节点
    free(stack_);
    stack->capacity--;
    return 0;
}

int push_Stack(Stack_Link *stack,Element_t val){
    Node * newnode=malloc(sizeof(Node));
    if(newnode==NULL)
        return -1;
    newnode->val=val;
    newnode->next=stack->top;
    stack->top=newnode;
    stack->capacity++;
    return 0;
}

