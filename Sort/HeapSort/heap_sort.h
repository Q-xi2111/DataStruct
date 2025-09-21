#ifndef __HEAP_SORT_H__
#define __HEAP_SORT_H__

#include "test_framework.h"

//创建堆排序空间
typedef struct{
    int length;                    //堆实际长度
    int capacity;               //存储数据的最大容量
    Element*data;
}HeapLink;                      

void Heapsort(SortTable *);

#endif
