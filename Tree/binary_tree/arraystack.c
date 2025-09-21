#include "stdio.h"
#include "arraystack.h"

void initArrayStack(ArrayStack *stack){
    stack->top=0;   //指向第一个位置
}

void pushArrayStack(ArrayStack *stack,TreeElement val){
    if(!isFullArrayStack(stack)){
        stack->data[stack->top]=val;
        stack->top++;
    }
    else
        fprintf(stderr,"Stack is full\n");
}

void popArrayStack(ArrayStack *stack){
    if(!isempty(stack))
        stack->top--;   //不需要擦除元素
}

TreeElement getTopArrayStack(const ArrayStack* stack){
    return stack->data[stack->top-1];
}

int isempty(const ArrayStack* stack) {
    return stack->top == 0; // 如果栈顶指针为0，表示栈为空
}

int isFullArrayStack(const ArrayStack *stack){
    return stack->top>=maxSize;
}