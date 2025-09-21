#ifndef __QUICK_FIND__
#define __QUICK_FIND__

#include "common.h"

//定义结构体，包含数据域，索引下标，存储数量
typedef struct __set_union{
    ELement * data;
    int * groupID;
    int n;
}QuickFind;

QuickFind * create_QuickFind(int n);
void release_QuickFind(QuickFind * setQF);
void init_QuickFind(QuickFind * setQF,ELement *data,int n);

int isSameQF(QuickFind *setQF,ELement a,ELement b);
void UnionQF(QuickFind *setQF,ELement a,ELement b);

#endif