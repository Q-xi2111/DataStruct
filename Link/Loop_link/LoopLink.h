#ifndef __LoopLink_H__
#define __LoopLink_H__
typedef int Element_H;
typedef struct LoopNode_{
    Element_H val;
    struct LoopNode_ *next;
}LoopNode;

typedef struct head_{
    LoopNode head;
    int capacity;
    LoopNode *rear;
}Loop_Head;

void Init_Loop_Head(Loop_Head *table);
//写插入操作
int insert_Loop_head(Loop_Head *table,Element_H val);
int insert_Loop_rear(Loop_Head *table,Element_H val);
int insert_Loop_anywhere(Loop_Head *table,int pos,Element_H val);
//显示操作
void show_Looplink(const Loop_Head *table);
//删除整个链表
void destroy_Loop_link(Loop_Head *table);
#endif