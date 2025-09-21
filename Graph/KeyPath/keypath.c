#include "stdio.h"
#include "stdlib.h"
#include "keypath.h"
#include "string.h"

static void edge_show(const AGraph *graph,int start,int end){
    if(start <graph->nodeNum && start>=0  && end>=0 &&end <graph->nodeNum ){
        Edge_Node *tmp=graph->nodes[start].fristEdge;
        while(tmp){
            if(tmp->id==end){
                int weight=tmp->weight;
                printf("<%s>----%d----<%s>",graph->nodes[start].show,weight,graph->nodes[end].show);
                break;
            }
            tmp=tmp->next;
        }
    }
}

/*
    *@array要显示的数组
    *@n，数组的长度
    *s,数组的名称
*/
static void show_array(int *array,int n,char *s){
    printf("%s:",s);
    for(int i=0;i<n;i++){
        printf("%d\t",array[i]);
    }
    printf("\n");
}

void keyPath(const AGraph *graph){
    //第一步先定义出ETV和LTV数组
    int *ETV=malloc(sizeof(int)*graph->nodeNum);
    if(ETV==NULL)   return;
    int *LTV=malloc(sizeof(int)*graph->nodeNum);
    if(LTV==NULL){
        free(ETV);
        return;
    }    
    memset(ETV,0,sizeof(int)*graph->nodeNum);
    //第二步接受graph的拓扑排序确定ETV
    int *toposort=malloc(sizeof(int)*graph->nodeNum);
    if(toposort==NULL)  return;
    if(TopologicalSortAGrap(graph,toposort,0)){                     //如果拓扑排序不返回0，那么说明图错误
        free(ETV);
        free(LTV);
        return;
    }
    for(int i=0;i<graph->nodeNum;i++){
        Edge_Node * edge=graph->nodes[toposort[i]].fristEdge;       //得到第一个结点的出度     
        while(edge){
            if(edge->weight+ETV[toposort[i]]>ETV[edge->id]){
                ETV[edge->id]=edge->weight+ETV[toposort[i]];               //如果弧尾的ETV+边的权值>弧头的ETV，更新弧头的ETV                                                                   //更新edge
            }
            edge=edge->next;                                                                         //更新edge
        }
    }
    //第二步就是找到LTV,先初始LTV为ETV中的最大值
    for (int i = 1; i < graph->nodeNum; i++) {
        LTV[i] = ETV[toposort[graph->nodeNum - 1]];
    }
    //之后通过逆向循环得到LTV
    for(int i=graph->nodeNum-1;i>=0;i--){
        Edge_Node *edge=graph->nodes[toposort[i]].fristEdge;
        while(edge){
            if(LTV[edge->id]-edge->weight<LTV[toposort[i]]){            //处理结点LTV-出度边的权值<当前LTV，更新
                LTV[toposort[i]]=LTV[edge->id]-edge->weight;
            }
            edge=edge->next;
        }
    }
    //到了这里基本上实现了关键路径，接下来最后一步显示
    show_array(ETV,graph->nodeNum,"ETV");
    show_array(LTV,graph->nodeNum,"LTV");
    for (int i = 0; i < graph->nodeNum; ++i) {		
        Edge_Node *edge = graph->nodes[i].fristEdge;
        // 遍历当前节点的所有出边
        while (edge) {
            // 关键路径的条件是：当前节点的最早开始时间（ETV）等于目标节点的最晚开始时间（LTV）减去边的权重
            if (ETV[i] == LTV[edge->id] - edge->weight) {
                printf("<%s> ---%d--- <%s>\n",
                    graph->nodes[i].show, edge->weight, graph->nodes[edge->id].show);
            }
            edge = edge->next;
        }
    }
    free(toposort);
    free(LTV);
    free(ETV);
}