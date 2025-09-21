#ifndef __CROSSLINK_GRAPG_H__
#define __CROSSLINK_GRAPG_H__

//十字链表

//边结构
typedef struct _edgeNode
{
    int tailVertex;                     //弧尾编号
    struct _edgeNode *tailnext;         //指向下一个以tailVertex为尾的边
    int headVertex;                     //弧头编号
    struct _edgeNode *headnext;         //指向下一个以headVertex为头的边
    int weight;                         //边的权值
} edgeNode;

//顶点结构
typedef struct{
    int id;
    char *show;
    edgeNode *fristIn;                  //节点的入度
    edgeNode *fristOut;                 //节点的出度
}CrossNode;

typedef struct{
    CrossNode *nodes;
    int NumNodes;
    int NumEdge;
    int MaxNode;                        //定义最大的节点数
}CrossGraph;

CrossGraph * createCrossGraph(int n);
void releaseCrossGraph(CrossGraph *graph);

void initCrossGraph(CrossGraph *graph,char * names[],int num);
void addCrossedge(CrossGraph *graph,int tail,int head,int w);

//计算id节点的入度
int InDegreeCrossNode(const CrossGraph *graph,int id);
//计算出度
int OutDegreeCrossNode(const CrossGraph *graph,int id);



#endif