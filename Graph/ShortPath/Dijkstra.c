#include "stdio.h"
#include "stdlib.h"
#include "Dijkstra.h"
#include "string.h"

#define path_disconnect -1

/*
    *@graph是一个邻接矩阵
    *@start为起始结点
    *@path计入start到各个结点路径，注意path结点各个下标对应start到相应下标最短路径前一个结点的下标，所以实现显示要用队列实现
    *@dist计入了start到各个结点的最小距离
*/
void DijkstraMGraph(const MGraph *graph, int start, int dist[], int path[]){
    if(start>=graph->nodeNum) return;
    //第一步内部定义激活数组，计入已经激活的结点
    int *visited=malloc(sizeof(int)*graph->nodeNum);
    memset(visited, 0, sizeof(int) * graph->nodeNum);
    //第二步激活结点start,并且更新dist和path
    for(int i=0;i<graph->nodeNum;i++){
        if(graph->edges[start][i]<INF){
            dist[i]=graph->edges[start][i];                     
            path[i]=start;                                        //如果边界点存在，更新dist和path            
        }else{
            path[i]=path_disconnect;
        }
    }
    visited[start]=1;
    path[start]=path_disconnect;
    dist[start]=0;
    //第三步找到path中值最小的点
    for(int i=0;i<graph->nodeNum-1;i++){
        int mini=INF;                                            //INF是最大值
        int Tmp_index=0;                                         //找到结点下标
        for(int j=0;j<graph->nodeNum;j++){
            if(visited[j]==0 && dist[j]<mini){                   //更新dist,找到已经计入dist的最小值结点，激活   
                mini=dist[j];
                Tmp_index=j;
            }
        }
        visited[Tmp_index]=1;
        //第四步是根据Tmp_index更新剩下的值
        for(int k=0;k<graph->nodeNum;k++){
            //这一步的逻辑很重要，边的长度+之前start到Tmp_index的路径长小于path[k],更新，并且path也更新
            if(visited[k]==0 && graph->edges[Tmp_index][k]+dist[Tmp_index] <dist[k]){       
                path[k]=Tmp_index;
                dist[k]=graph->edges[Tmp_index][k]+dist[Tmp_index];
            }
        }
    }
    free(visited);
}

/*
    *@ 从path信息打印出pos编号的顶点 到 源点的最短路径 
    *@ graph为图
    *@ pos指明要显示结点的下标    
*/
void showShortPath(const int path[],const MGraph *graph,int pos){
    int *lists=malloc(sizeof(int)*graph->nodeNum);               //存储path的有效值
    if(lists==NULL) return;
    int top=-1;
    while(path[pos]!=path_disconnect){
        lists[++top]=pos;                                        //第一个存储的是pos自身
        pos=path[pos];
    }
    lists[++top]=pos;                                            //最后一次的pos没有更新
    while(top>=0){
        printf("%d\t",lists[top--]);
    }
    printf("\n");
    free(lists);
}
