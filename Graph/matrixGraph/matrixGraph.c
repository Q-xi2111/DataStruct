#include "matrixGraph.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"

//对邻接表进行初始化
void initMGraph(MGraph *graph,char *names[],int nodenum,int directed,int edgevalue){
    graph->directed=directed;
    graph->nodeNum=nodenum;
    graph->MGraph_Visitarray=malloc(sizeof(int)*nodenum);
    graph->edgeNum=0;
    memset(graph->vex, 0, sizeof(MatrixVertex)*nodenum); 
    memset(graph->edges,0,sizeof(int)*MaxNode*MaxNode);
    memset(graph->MGraph_Visitarray,0,sizeof(graph->MGraph_Visitarray)*nodenum);
    for(int i=0;i<nodenum;i++){
        graph->vex[i].id=i;
        graph->vex[i].show=names[i];
        for(int j=0;j<nodenum;j++){                                     
            graph->edges[i][j]=edgevalue;                               //将边的权值赋值为edgevalue
        }
    }
}


//用于判断边是否存在,存在返回1，不存在返回0
static int isedge(int weight){
    if(weight>0 && weight<INF){
        return 1;
    }
    return 0;
}

/*
    @*在矩阵中添加关系
    @*x表示弧尾
    @*y表示弧头
    @*w表示权值
*/
void addMGraphEdge(MGraph *graph,int x,int y,int w){
    if(x<0 || x>graph->nodeNum-1){                          
        return;
    }
    if(y<0 || y>graph->nodeNum-1){                          //坐标不符合，返回
        return;
    }                                           
    if(!isedge(graph->edges[x][y])){                        //isedge判断边是否存在         
        graph->edges[x][y]=w;
        if(graph->directed==0){                             //如果图无向，再矩阵对称位置添加对应的值
            graph->edges[y][x]=w;              
        }
        graph->edgeNum++;
    }
}



void visitMGraphNode(MatrixVertex* node) {
	printf("\t%s", node->show);
}



/*
    *@类似于树的前序遍历
    *@v表示遍历起始的下标
*/
void DFS_MGraph(MGraph *graph,int v){
    if(v<0 || v>=graph->nodeNum){
        return;
    }  
    visitMGraphNode(&graph->vex[v]);
    graph->MGraph_Visitarray[v]=1;
    for(int j=0;j<graph->nodeNum;j++){
        if(!graph->MGraph_Visitarray[j] && isedge(graph->edges[v][j])){
            DFS_MGraph(graph,j);
        }
    }
}


/*
    *@使用列表实现
*/
void BFS_MGraph(MGraph *graph,int v){
    memset(graph->MGraph_Visitarray,0,sizeof(graph->MGraph_Visitarray)*graph->nodeNum);
    int Queue[MaxNode];             //不需要担心越界了
    int front=0,rear=0;             //定义针头，针尾
    Queue[rear]=v;
    rear=(rear+1)%MaxNode;
    graph->MGraph_Visitarray[v]=1;
    int tmp;
    while(front!=rear){
        //每次循环读取
        tmp=Queue[front];
        front=(front+1)%MaxNode;
        visitMGraphNode(&graph->vex[tmp]);
        for(int i=0;i<graph->nodeNum;i++){
            if(isedge(graph->edges[tmp][i]) && !graph-> MGraph_Visitarray[i]){
                Queue[rear]=i;
                rear=(rear+1)%MaxNode;
                graph->MGraph_Visitarray[i]=1;                                     //关键，存入队列之后标记
            }
        }
    }
}


