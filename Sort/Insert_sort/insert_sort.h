#ifndef __INSERT_SORT_H__
#define __INSERT_SORT_H__

#include "test_framework.h"

//普通插入排序
void insert_sort(SortTable *table);

/*
    *@希尔排序
    *@有两个优点：
        @1.在数据量小的情况下，O(n)与O(n*n)没有太大差别
        @2.经过如此排序，最后进行插入排序是数据排布相对有序，接近O(n)
    *@注意：希尔排序是不稳定的
*/
void shell_sort(SortTable *table);

#endif