#ifndef __ADJACENCYLIST_H__
#define __ADJACENCYLIST_H__



#define INF 1E8

typedef struct _Edge_node{
    int id;                     //边表节点的编号
    int weight;                 //边的权值
    struct _Edge_node *next;    //指向下一个边节点    
}Edge_Node;

typedef struct {
    int id;                     //顶点表节点的编号
    char *show;                 //存储的内容
    Edge_Node *fristEdge;       //指向第一个表节点
}ArcNode;

typedef struct {
    ArcNode *nodes;             
    int *visited;               //服务于后续遍历
    int nodeNum;                //实际节点数
    int MaxNode;                //最大的节点数
    int edgeNUm;                //边的数量
    int directed;               //该值为1表示有向图，为0表示无向图   
}AGraph;

//创建一个能存储n顶点的图
AGraph * createAGraph(int n);

//释放图
void releaseAGraph(AGraph *graph);

/*
    *@初始化图
    *@一般用于初始化结点的值以及directed取向
*/
void InitAGraph(AGraph *graph,char *names[],int Nodenum,int directed);

/*
    *@x:弧尾节点的编号
    *@y:弧头节点的编号
    *@w:边的权值
*/
void addEdge_AGraph(AGraph *graph,int x,int y,int w);


void visitAGraphNode(const ArcNode *node);

/*
    *@ 深度优先搜索（DFS）
    *@v:开始的坐标
*/
void DFS_AGraph(const AGraph *graph, int v);

// 广度优先搜索（BFS）
void BFS_AGraph(const AGraph *graph, int v);

// 重置访问标记数组，将所有顶点标记为未访问
void resetAGraphVisited(AGraph *graph);



#endif