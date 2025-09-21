#include "stdio.h"
#include "stdlib.h"
#include "adjacencyList.h"


void setupGraph(AGraph *graph) {
	char *names[] = {"A", "B", "C", "D", "E"};
	InitAGraph(graph, names, sizeof(names)/sizeof(names[0]), 1);

	addEdge_AGraph(graph, 0, 4, 1);
    addEdge_AGraph(graph, 0, 1, 1);
    addEdge_AGraph(graph, 0, 3, 1);
    addEdge_AGraph(graph, 0, 3, 3);
	
	addEdge_AGraph(graph, 1, 4, 1);
	addEdge_AGraph(graph, 1, 2, 1);
	addEdge_AGraph(graph, 2, 0, 1);
	addEdge_AGraph(graph, 3, 2, 1);
}

int main() {
	int n = 5;
	AGraph *graph = createAGraph(n);
	setupGraph(graph);
	DFS_AGraph(graph, 0);
    printf("\nGraph has %d edgenodes",graph->edgeNUm);
    printf("\ntarget weight is 3,actual weight is %d",graph->nodes[0].fristEdge->weight);
	resetAGraphVisited(graph);
	BFS_AGraph(graph,0);
    releaseAGraph(graph);
	return 0;
}