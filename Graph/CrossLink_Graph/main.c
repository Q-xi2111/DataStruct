#include <stdio.h>
#include <stdlib.h>
#include "CrossLink_Graph.h"

void setupCrossGraph(CrossGraph *graph) {
    char *nodeName[] = {"V0", "V1", "V2", "V3"};
    initCrossGraph(graph, nodeName, 4);
    addCrossedge(graph, 0, 3, 1);
    addCrossedge(graph, 1, 0, 1);
    addCrossedge(graph, 1, 2, 1);
    addCrossedge(graph, 2, 0, 1);
    addCrossedge(graph, 2, 1, 1);
}

int main() {
    int n = 4;
    CrossGraph *graph = createCrossGraph(n);
    if (graph == NULL) {
        return -1;
    }
    setupCrossGraph(graph);
	printf("%d",OutDegreeCrossNode(graph,2));
    releaseCrossGraph(graph);

    return 0;
}