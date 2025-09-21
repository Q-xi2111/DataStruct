#include "stdio.h"
#include "stdlib.h"
#include "keypath.h"



AGraph *setupAGrap() {
	char *names[] = {"V0", "V1", "V2", "V3",
					 "V4", "V5", "V6", "V7",
					 "V8"};
	int n = sizeof(names)/sizeof(names[0]);
	AGraph *grap = createAGraph(n);
	if (grap == NULL) {
		return NULL;
	}
	InitAGraph(grap, names, n, 1);
	addEdge_AGraph(grap, 0, 1, 6);
	addEdge_AGraph(grap, 0, 2, 4);
	addEdge_AGraph(grap, 0, 3, 5);
	addEdge_AGraph(grap, 1, 4, 1);
	addEdge_AGraph(grap, 2, 4, 1);
	addEdge_AGraph(grap, 3, 5, 2);
	addEdge_AGraph(grap, 4, 6, 9);
	addEdge_AGraph(grap, 4, 7, 7);
	addEdge_AGraph(grap, 5, 7, 4);
	addEdge_AGraph(grap, 6, 8, 2);
	addEdge_AGraph(grap, 7, 8, 4);
	return grap;
}

int main() {
	AGraph *graph = setupAGrap();
	if (graph == NULL) {
		return -1;
	}
	keyPath(graph);
	return 0;
}