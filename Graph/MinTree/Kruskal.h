#ifndef __KRUSKAL_H__
#define __KRUSKAL_H__

#include "matrixGraph.h"
#include "common.h"


// 从邻接矩阵中初始化边集数组，返回值表示边集数组的个数
void initEdgeSet(const MGraph *graph, EdgeSet *edges);

// 排序边集数组
void sortEdgeSet(EdgeSet *edges, int num);

// Kruskal算法
int KruskalMGraph(const EdgeSet *edges, int num, int node_num, EdgeSet *result);
#endif 
