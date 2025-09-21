#include "stdio.h"
#include "stdlib.h"
#include "matrixGraph.h"

void testMatrixGraph(MGraph *grap) {
	char *nodeName[] = {"V1", "V2", "V3", "V4", "V5", "V6", "V7", "V8"};
	initMGraph(grap, nodeName, sizeof(nodeName) / sizeof(nodeName[0]), 0, 0);
	addMGraphEdge(grap, 0, 1, 1);
	addMGraphEdge(grap, 0, 2, 1);
	addMGraphEdge(grap, 1, 3, 1);
	addMGraphEdge(grap, 1, 4, 1);
	addMGraphEdge(grap, 2, 5, 1);
	addMGraphEdge(grap, 2, 6, 1);
	addMGraphEdge(grap, 3, 7, 1);
	addMGraphEdge(grap, 4, 7, 1);
	addMGraphEdge(grap, 5, 6, 1);
}

int main() {
	MGraph g1;
	testMatrixGraph(&g1);
	printf("graph have %d edge!\n", g1.edgeNum);
	DFS_MGraph(&g1, 0);
	printf("\n");
	BFS_MGraph(&g1, 0);
	return 0;
}