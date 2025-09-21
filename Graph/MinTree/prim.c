#include "stdio.h"
#include "stdlib.h"
#include "prim.h"


/*
    prim是一个点一个点去寻找最短的边，且最短的边没有与其它以及找到了的结点连通，这样一步一步构建整个树
*/
// int PrimMGraph(const MGraph *graph, int startV, EdgeSet *result){
//     int sum=0;                                                              //返回权值
//     //建立一个数组用于存储一个结点与之连通边的权值
//     int *weights=malloc(sizeof(int)*graph->nodeNum);
//     //另外一个数组用于存储是否激活了该节点（存储下标）
//     int *visit_nodes=malloc(sizeof(int)*graph->nodeNum);
//     //第一步：先针对startV进行初始化
//     if(startV>=graph->nodeNum || startV<0)  return -1;                                  //如果开始结点不在图里面，那么返回
//     for(int i=0;i<graph->nodeNum;i++){
//         if(graph->edges[startV][i]){
//             weights[i]=graph->edges[startV][i];                             //存储starv周边结点的值,i对应结点的下标
//         }else{
//             weights[i]=INF;                                     
//         }
//         visit_nodes[i]=0;                                                    //顺便将visit_nodes初始化
//     }
//     visit_nodes[startV]=1;                                                   //激活结点V
//     int last=startV;                                                        //last记录最新激活的结点
//     for(int i=0;i<graph->nodeNum-1;i++){                                    //遍历前n个结点
//         int min=INF,k=0;                                                    //找出最小值来min,k记录权值最小的下标
//         for(int j=0;j<graph->nodeNum;j++){                                  //遍历结点的边结构
//            if(weights[j]!=0 && weights[j]<min && visit_nodes[j]==0){
//                 min=weights[j];                                             
//                 k=j;                                                        //k表示连接最小边的下标
//            }
//         }
//         //min存储了最新激活结点周围边的最小值，k是连接最小值结点的下标
//         visit_nodes[k]=1;
//         sum+=min;
//         //接下来更新weights，result
//         result[i].begin=last;                                               //last表示
//         result[i].end=k;
//         result[i].weight=min;
//         last=k;
//         for(int l=0;l<graph->nodeNum;l++){
//             if(graph->edges[last][l]){
//                 weights[l]=graph->edges[last][l];                             //存储starv周边结点的值,l对应结点的下标
//             }else{
//                 weights[l]=INF;
//             }
//         }
//     }
//     return sum;
// }

int PrimMGraph(const MGraph *graph, int startV, EdgeSet *result){
    
}