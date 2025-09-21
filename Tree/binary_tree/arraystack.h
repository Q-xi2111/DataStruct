#ifndef __ARRAY_STACK_H__
#define __ARRAY_STACK_H__
#include "Binary_tree.h"
#define maxSize    16
typedef void* TreeElement ;

typedef struct{
    TreeElement data[maxSize];
    int top;
}ArrayStack;

//采用递增空栈

//初始化
void initArrayStack(ArrayStack *stack);

//push与pop操作
void pushArrayStack(ArrayStack *stack,TreeElement val);
void popArrayStack(ArrayStack *stack);

//读取值
TreeElement getTopArrayStack(const ArrayStack* stack);

//检查是否为空or满
int isempty(const ArrayStack *stack);
int isFullArrayStack(const ArrayStack *stack);
#endif