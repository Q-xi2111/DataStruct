#ifndef __SWAPSORT_H__
#define __SWAPSORT_H__

#include "test_framework.h"

//版本1：普通冒泡排序
void Bubblesort_Version_1(SortTable *);

//版本2：加入一点改进，如果没有数据交换了，就终止剩下的操作(此时数据排列整齐了)
void Bubblesort_Version_2(SortTable *);


/*
    根据实际测试，只有当数据排列很整齐的情况下，version2的效率才会比version1好
    虽然理论上version2的算法效率高于version1，但仍有其它因素的影响
*/

//版本三：和版本2的思想一样，设定一个pos，指向最新的排序点
void Bubblesort_Version_3(SortTable *);

void QuickSort(SortTable *);


#endif