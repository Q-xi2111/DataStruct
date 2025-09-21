#ifndef TOPOLOGICAL_SORT_H
#define TOPOLOGICAL_SORT_H

#include "../Adjacency_List/adjacencyList.h"

/* 
    *@拓扑排序，返回1表示有向有环，0表示无环，-1表示错误
    *@在函数中实现路径显示    
    *@target数组存储返回的路径
    *@show表示是否显示拓扑排序的结点情况,0不显示，其它任意值都显示
*/
int TopologicalSortAGrap(const AGraph *graph,int *target,int show);

#endif 
