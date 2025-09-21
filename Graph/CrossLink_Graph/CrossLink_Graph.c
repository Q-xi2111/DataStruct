#include "stdio.h"
#include "stdlib.h"
#include "CrossLink_Graph.h"

CrossGraph * createCrossGraph(int n){
    CrossGraph *graph=malloc(sizeof(CrossGraph));
    if(graph){
        graph->nodes=malloc(sizeof(CrossNode)*n);
        if(graph->nodes){
            graph->MaxNode=n;
            graph->NumEdge=0;
            graph->NumNodes=0;
            return graph;
        }
        free(graph);
        return NULL;
    }
    return NULL;

}

void releaseCrossGraph(CrossGraph *graph){
    if(graph){
        if (graph->nodes) {
            for (int i = 0; i < graph->NumNodes; i++) {
                edgeNode *p = graph->nodes[i].fristOut;
                while (p) {
                    edgeNode *tmp = p->tailnext;
                    free(p);                                    // 释放边节点（同时属于出边和入边）
                    graph->NumEdge--;
                    p = tmp;
                }
                graph->nodes[i].fristIn = NULL;                 // 避免悬垂指针
            }
        graph->NumNodes=0;
        free(graph->nodes);
    }
        printf("Graph still has %d Crossnode and %d edgeNode",graph->NumNodes,graph->NumEdge);
        free(graph);
    }
}

void initCrossGraph(CrossGraph *graph, char * names[],int num){
    if(graph && num<=graph->MaxNode){
        for(int i=0;i<num;i++){
            graph->nodes[i].fristIn=graph->nodes[i].fristOut=NULL;
            graph->nodes[i].id=i;
            graph->nodes[i].show=names[i];
            graph->NumNodes=num;
        }
    }
}

//添加边节点
static edgeNode * createEdgenode(int tail,int head,int w){
    edgeNode * node=malloc(sizeof(edgeNode));
    node->tailnext=node->headnext=NULL;
    node->headVertex=head;
    node->tailVertex=tail;
    node->weight=w;
    return node;
}

/*
    *这里不在考虑边节点是否存在的情况(不刷新权值,直接建立新的边)
    *其它参数都很好理解
*/
void addCrossedge(CrossGraph *graph,int tail,int head,int w){
    //先建立边结构，并且更新tail节点的出度
    if(tail<0 || tail>=graph->NumNodes || head<0 || head>=graph->NumNodes) return;
    edgeNode *tmp=createEdgenode(tail,head,w);
    tmp->tailnext=graph->nodes[tail].fristOut;                                                            //此时是出度
    graph->nodes[tail].fristOut=tmp;
    //更新head节点的入度
    tmp->headnext=graph->nodes[head].fristIn;
    graph->nodes[head].fristIn=tmp;
    graph->NumEdge++;
    printf("Added edge from %d to %d\n", tail, head);
}


//计算id节点的入度
int InDegreeCrossNode(const CrossGraph *graph,int id){
    int result=0;
    if(graph && id<graph->NumNodes){  
        edgeNode *p=graph->nodes[id].fristIn;
        while(p){
            result++;
            p=p->headnext;
        }
    }
    //printf("Node_id is %d's InNode is %d\n",id,result);
    return result;
}

//计算出度
int OutDegreeCrossNode(const CrossGraph *graph,int id){
    int result=0;
    if(graph && id<graph->NumNodes){  
        edgeNode *p=graph->nodes[id].fristOut;
        while(p){
            result++;
            p=p->tailnext;
        }
    }
    //printf("Node_id is %d's OutNode is %d\n",id,result);
    return result;
}
