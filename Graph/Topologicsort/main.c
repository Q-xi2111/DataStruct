#include "stdio.h"
#include "stdlib.h"
#include "Topologicsort.h"




AGraph *createAGraph1() {
	char *names[] = {"0", "1", "2", "3", "4", "5", "6"};
	int n = sizeof(names)/sizeof(names[0]);
	AGraph *graph = createAGraph(n);
	if (graph == NULL) {
		return NULL;
	}

	InitAGraph(graph, names, n, 1);
	addEdge_AGraph(graph, 0, 1, 1);
	addEdge_AGraph(graph, 0, 2, 1);
	addEdge_AGraph(graph, 0, 3, 1);
	addEdge_AGraph(graph, 1, 2, 1);
	addEdge_AGraph(graph, 1, 4, 1);
	addEdge_AGraph(graph, 2, 4, 1);
	addEdge_AGraph(graph, 2, 5, 1);
	addEdge_AGraph(graph, 3, 5, 1);
	addEdge_AGraph(graph, 4, 6, 1);
	addEdge_AGraph(graph, 5, 4, 1);
	addEdge_AGraph(graph, 5, 6, 1);

	return graph;
}

AGraph *createAGraph2() {
	//                0    1    2    3    4
	char *names[] = {"A", "B", "C", "D", "E"};
	int n = sizeof(names)/sizeof(names[0]);
	AGraph *graph = createAGraph(n);
	if (graph == NULL) {
		return NULL;
	}
	InitAGraph(graph, names, n, 1);
	addEdge_AGraph(graph, 0, 1, 1);
	addEdge_AGraph(graph, 0, 2, 1);
	addEdge_AGraph(graph, 1, 3, 1);
	addEdge_AGraph(graph, 2, 4, 1);
	addEdge_AGraph(graph, 3, 4, 1);
	addEdge_AGraph(graph, 4, 1, 1);
	return graph;
}


void test_01(){
    AGraph *graph = createAGraph1();
	int *target=malloc(sizeof(int)*graph->nodeNum);
	int result = TopologicalSortAGrap(graph,target,1);
	printf("\n result is %d\n", result);
	printf("target:");
	for(int i=0;i<graph->nodeNum;i++){
		printf("%d\t",target[i]);
	}
	free(target);
	releaseAGraph(graph);
}

void test_02(){
    AGraph *graph = createAGraph2();
	int *target=malloc(sizeof(int)*graph->nodeNum);
	int result = TopologicalSortAGrap(graph,target,1);
	printf("\n result is %d\n", result);
	printf("target:");
	for(int i=0;i<graph->nodeNum;i++){
		printf("%d\t",target[i]);
	}
	free(target);
	releaseAGraph(graph);
}


int main(){
    test_01();
	printf("\n");
    test_02();
    return 0;
}
	


