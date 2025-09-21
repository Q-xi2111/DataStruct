#ifndef __DJKSTAR_H__
#define __DJKSTRA_H__

#include "matrixGraph.h"

/* Dijkstra算法，以start为源点，dist记录图中每个顶点到单源点的最短路径
 * path数组记录每个节点从哪里访问的
 */
void DijkstraMGraph(const MGraph *graph, int start, int dist[], int path[]);
/* 从path信息打印出pos编号的顶点 到 源点的最短路径 */
void showShortPath(const int path[],const MGraph *graph ,int pos);



#endif