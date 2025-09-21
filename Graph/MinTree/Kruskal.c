#include "stdio.h"
#include "stdlib.h"
#include "Kruskal.h"

EdgeSet * create_Edges(const MGraph *graph){
    EdgeSet *edges = malloc(graph->edgeNum * sizeof(EdgeSet));
    if(edges)
        return edges;
    return NULL;
}

// 从邻接矩阵中初始化边集数组，返回值表示边集数组的个数
void initEdgeSet(const MGraph *graph, EdgeSet *edges){
    //遍历上三角,注意这里的edges是要提前初始化的
    int flag=0;
    for(int i=0;i<graph->nodeNum;i++){
        for(int j=i+1;j<graph->nodeNum;j++){
            if(graph->edges[i][j]){
                edges[flag].begin=i;
                edges[flag].end=j;
                edges[flag].weight=graph->edges[i][j];
                flag++;
            }
        }
    }
}

//交换边集数组下标i和下标j的值
static void swap(EdgeSet *edges,int i,int j){
    EdgeSet tmp=edges[i];
    edges[i]=edges[j];
    edges[j]=tmp;
}

/* 
    *@排序边集数组
    *@edges为待排序的边集数组
    *@num为排序的个数
*/
void sortEdgeSet(EdgeSet *edges, int num){     
    for(int i=0;i<num;i++){
        for(int j=num-1;j>i;j--){
            if(edges[j].weight<edges[j-1].weight){
                swap(edges,j,j-1);
            }
        }
    }
    printf("weight sort:\n");
    for(int i=0;i<num;i++){
        printf("%d---%d---%d\n",edges[i].begin,edges[i].end,edges[i].weight);
    }
}

/*
    *@root是在Kruskal中定义的根节点数组
    *@a是查找结点的下标，起始时根结点等于自身
*/
static int findRoot(int *root, int a) {
    if (a != root[a]) {
        root[a] = findRoot(root, root[a]);  // 路径压缩
    }
    return root[a];
}

// Kruskal算法
int KruskalMGraph(const EdgeSet *edges, int edge_num, int node_num, EdgeSet *result){
    //1.第一步先建立根数组
    int *uSet=malloc(sizeof(int)*node_num);
    if(uSet==NULL) return -1;
    for(int i=0;i<node_num;i++){
        uSet[i]=i;
    }
    //2.第二步计算最小权值，并且返回最小生成树的边结构
    int sum=0,count=0;      //sum计算权值，count计算挑出的边个数，到等于node_num--时要返回
    for(int j=0;j<edge_num;j++){
        int root_begin=findRoot(uSet,edges[j].begin);
        int root_end=findRoot(uSet,edges[j].end);
        if(root_begin!=root_end){
            uSet[root_begin]=root_end;                              //将弧尾的根更新为弧头的根
            result[count]=edges[j];                                 //计入到result中
            sum+=edges[j].weight;
            count++;
            if(count==node_num-1){
                break;
            }

        }
    }
    free(uSet);
    return sum;
}