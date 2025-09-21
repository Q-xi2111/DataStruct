#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "Topologicsort.h"


int TopologicalSortAGrap(const AGraph *graph,int * target,int show){
    if(graph->directed==0)  return  -1;                     //无向环没有拓扑排序
    int target_num=-1;                                      //用于target的存储
    int count_node=0;                                       //记录几个结点访问
    //第一步，初始化入度数组
    int * inDegree=malloc(sizeof(int)*graph->nodeNum);
    if(inDegree==NULL)  return -1;
    memset(inDegree,0,sizeof(int)*graph->nodeNum);
    //注意graph的表是出度
    Edge_Node *tmp=malloc(sizeof(Edge_Node));
    for(int i=0;i<graph->nodeNum;i++){
        if(graph->nodes[i].fristEdge){                      //结点存在出边
            tmp=graph->nodes[i].fristEdge;
            while(tmp){
                inDegree[tmp->id]++;                        //这里的id是出度
                tmp=tmp->next;                          
            }
        }
    }     
    //第二步，找到起始的起点，入度为0的点
    int top=-1;                                             //存储待处理的结点
    int *stack=malloc(sizeof(int)*graph->nodeNum);
    if(stack==NULL){
        free(inDegree);
        return -1;
    }               
    for(int i=0;i<graph->nodeNum;i++){
        if(inDegree[i]==0){
            stack[++top]=i;                                 //这里存储了第一个结点了
        }
    }
    //第三步，更新
    while(top>=0){
        int tmp_node=stack[top--];
        count_node++;
        if(show)      visitAGraphNode(&graph->nodes[tmp_node]);
        target[++target_num]=graph->nodes[tmp_node].id;
        tmp=graph->nodes[tmp_node].fristEdge;
        while(tmp){
            inDegree[tmp->id]--;
            if(inDegree[tmp->id]==0){                       //每次减下之后检查
                stack[++top]=tmp->id;
            }
            tmp=tmp->next;
        }
    }
    free(stack);
    free(inDegree);
    if(count_node==graph->nodeNum){
        return 0;
    }else{
        //如果无向图，将result清零
        memset(target,0,sizeof(int)*graph->nodeNum);
        return 1;
    }
}