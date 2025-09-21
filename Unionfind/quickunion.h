#ifndef __QUICK_UNION_H__
#define __QUICL_UNION_H__
#include "common.h"

typedef struct{
    ELement *data;
    int *parent;
    int *size;
    int n;
}QuickUnion_set;        

//接下来定义一个结点结构，用于链式结构存储
typedef struct _node{
    struct _node *next;
    int Index;          //用于存放索引值
}SetNode;

QuickUnion_set * create_Quickunion_set(int n);
//注意，后续node关于栈的是用完丢了，不需要考虑释放问题
void release_Quickunion_set(QuickUnion_set * QUset);         
void init_Quickunion_set(QuickUnion_set * QUset,ELement * data,int n);

int isSameQU(QuickUnion_set *QUset,ELement a,ELement b);
void QU_union(QuickUnion_set *QUset,ELement a,ELement b);

#endif