#ifndef __PRIM_H__
#define __PRIM_H__
#include "matrixGraph.h"
#include "common.h"

/* graph: 表示指向邻接矩阵的图结构
 * startV:表示激活的第一个顶点坐标
 * result:表示最小生成树的边的激活情况
 */
int PrimMGraph(const MGraph *graph, int startV, EdgeSet *result);

#endif 
