#ifndef __ARRAY_STACK_H__
#define __ARRAY_STACK_H__

#define MaxSize    16
typedef int Element;
typedef struct{
    Element data[MaxSize];
    int top;
}ArrayStack;

//采用递增空栈

//初始化
void initArrayStack(ArrayStack *stack);

//push与pop操作
void pushArrayStack(ArrayStack *stack,Element val);
void popArrayStack(ArrayStack *stack);

//读取值
Element getTopArrayStack(const ArrayStack* stack);

//检查是否为空or满
int isempty(const ArrayStack *stack);
int isFullArrayStack(const ArrayStack *stack);
#endif