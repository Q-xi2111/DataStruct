#include "stdio.h"
#include "stdlib.h"
#include "adjacencyList.h"
#include "string.h"

//创建一个能存储n顶点的图
AGraph * createAGraph(int n){
    AGraph *graph=malloc(sizeof(AGraph));
    graph->nodes=malloc(sizeof(ArcNode)*n);
    graph->visited=malloc(sizeof(int)*n);
    if(graph->nodes==NULL || graph->visited==NULL){
        free(graph);
        return NULL;
    }
    graph->MaxNode=n;
    graph->nodeNum=graph->edgeNUm=0;
    memset(graph->nodes,0,sizeof(graph->nodes)*n);
    memset(graph->visited,0,sizeof(graph->visited)*n);
    return graph;
}

//释放图
void releaseAGraph(AGraph *graph) {
    if (graph) {
        if (graph->nodes) {
            for (int i = 0; i < graph->nodeNum; i++) {                  //注意边结构的释放
                Edge_Node *current = graph->nodes[i].fristEdge; 
                while (current) {
                    Edge_Node *temp = current;
                    current = current->next;
                    free(temp);
                }
            }
            free(graph->nodes);
            graph->nodes = NULL;  
        }
        if (graph->visited) {
            free(graph->visited);
            graph->visited = NULL;  
        }
        free(graph);
        graph = NULL;  
    }
}

//初始化图
void InitAGraph(AGraph *graph,char *names[],int Nodenum,int directed){
    if(Nodenum>graph->MaxNode){
        return ;
    }
    graph->directed=directed;
    graph->nodeNum=Nodenum;
    for(int i=0;i<Nodenum;i++){
        graph->nodes[i].fristEdge=NULL;
        graph->nodes[i].id=i;
        graph->nodes[i].show=names[i];
    }
}

//用于判读节点是否存在
static int Is_EdgeNode_existence(AGraph *graph,int x,int y){
    Edge_Node *tmp=graph->nodes[x].fristEdge;
    while(tmp){
        if(tmp->id==y){
            return 1;
        }
        tmp=tmp->next;
    }
    return 0;
}

static void change_Edgeweight(AGraph *graph,int x,int y,int w){
    Edge_Node *tmp=graph->nodes[x].fristEdge;
    while(tmp){
        if(tmp->id==y){
            tmp->weight=w;
            return ;
        }
        tmp=tmp->next;
    }
}

/*
    *创建边表节点
*/
static Edge_Node * create_Edge_Node(int v,int w){
    Edge_Node * node=malloc(sizeof(Edge_Node));
    if(node){
        node->id=v;
        node->next=NULL;
        node->weight=w;
        return node;
    }
    return NULL;
}

/*
    *@x:弧尾节点的编号
    *@y:弧头节点的编号
    *@w:边的权值
*/
void addEdge_AGraph(AGraph *graph,int x,int y,int w){
    if(x<0 || x>=graph->nodeNum || y<0 || y>=graph->nodeNum)
        return ;
    if(x==y) return;                                                
    if(Is_EdgeNode_existence(graph,x,y)){                               //查找边是否穿在，如果存在则改变该边的值
         change_Edgeweight(graph,x,y,w);
         if(!graph->directed)
            change_Edgeweight(graph,y,x,w);
        return;
    }
    Edge_Node * tmp=create_Edge_Node(y,w);                              //如果边不存在，则创建边
    tmp->next=graph->nodes[x].fristEdge;
    graph->nodes[x].fristEdge=tmp;                                      //跟链表操作一样
    graph->edgeNUm++;
    //如果是无向图的情况
    if(!graph->directed){
        tmp=create_Edge_Node(x,w);
        tmp->next=graph->nodes[y].fristEdge;
        graph->nodes[y].fristEdge=tmp;
        graph->edgeNUm++;
    }
}

void visitAGraphNode(const ArcNode *node){
    printf("\t%s",node->show);
}


void DFS_AGraph(const AGraph *graph, int v){
    if(v<0 || v>=graph->nodeNum)            
        return;
    visitAGraphNode(&graph->nodes[v]);              //访问结点V
    graph->visited[v]=1;                            //标记
    Edge_Node *tmp=graph->nodes[v].fristEdge;       //此时找到v的第一个结点
    while(tmp){                                     
        if(!graph->visited[tmp->id]){               //如果没有访问过，就以tmp为新的结点开始深度搜索
            DFS_AGraph(graph,tmp->id);
        }
        tmp=tmp->next;                              //找下一个结点
    }
}

#define QueueNum    10                              //随便给一个值，虽然不是很严谨

// 广度优先搜索（BFS）
void BFS_AGraph(const AGraph *graph, int v){
    if(v<0 || v>=graph->nodeNum)
        return;
    int Queue[QueueNum];                              
    int rear=0,front=0,cur;
    Queue[rear]=v;
    rear=(rear+1)%QueueNum;                         //放入队列之后就进行标记
    graph->visited[v]=1;
    while(front!=rear){
        cur=Queue[front];                           //cur为标记结点的下标
        front=(front+1)%QueueNum;                   //更新front
        visitAGraphNode(&graph->nodes[cur]);        //访问cur
        Edge_Node *p=graph->nodes[cur].fristEdge;
        while(p){
            if(!graph->visited[p->id]){             //将未访问的结点放入队列中等待访问
                Queue[rear]=p->id;
                rear=(rear+1)%QueueNum;             
                graph->visited[p->id]=1;
            }
            p=p->next;
        }
    }  
}

// 重置访问标记数组，将所有顶点标记为未访问
void resetAGraphVisited(AGraph *graph){
    if(graph)
        memset(graph->visited,0,sizeof(graph->visited)*graph->nodeNum);
}

