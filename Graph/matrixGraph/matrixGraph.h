#ifndef __MATRIXGTAPH_H__
#define __MATRIXGTAPH_H__

#define MaxNode 15                      //定义节点数量
#define INF     1E8                     //定义边的最大权值

/*
    *@邻接矩阵的优缺点：
    *1.优点：能快速判断顶点之间的连接关系能快速计算出度和入度
*/

//定义节点结构
typedef struct{
    int id;                             //节点id
    char *show;                         //节点的内容
}MatrixVertex;

typedef struct 
{
    int *MGraph_Visitarray;
    MatrixVertex vex[MaxNode];         //用于存储节点的信息
    int nodeNum;                       //实际邻接矩阵的节点数量
    int edges[MaxNode][MaxNode];       //存储边的结构，里面存放边的权值
    int edgeNum;                       //边的数量
    int directed;                      //是否有向
}MGraph;

/*
    *@graph：初始化表
    *@names:各节点的名字
    *@nodenum:节点的数量
    *@directed:非零值表示有向
    *@edgevalue:初始化边的值
*/
void initMGraph(MGraph *graph,char *names[],int nodenum,int directed,int edgevalue);

/*
    *@graph:要操作的表
    *@x:弧尾节点的编号
    *@y:弧头节点的编号
    *@w:边的权值
*/
void addMGraphEdge(MGraph *graph,int x,int y,int w);

void visitMGraphNode(MatrixVertex *node);


void DFS_MGraph(MGraph *graph,int v);
void BFS_MGraph(MGraph *graph,int v);


#endif
