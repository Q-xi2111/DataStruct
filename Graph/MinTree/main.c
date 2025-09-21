#include "stdio.h"
#include "stdlib.h"
#include "Kruskal.h"
#include "prim.h"

void setupMGraph(MGraph *graph, int edgeValue) {
	//				  0    1    2    3    4    5   6
	char *names[] = {"A", "B", "C", "D", "E", "F", "G"};
	initMGraph(graph, names, sizeof(names)/sizeof(names[0]), 0, edgeValue);
	addMGraphEdge(graph, 0, 1, 12);
	addMGraphEdge(graph, 0, 5, 16);
	addMGraphEdge(graph, 0, 6, 14);
	addMGraphEdge(graph, 1, 2, 10);
	addMGraphEdge(graph, 1, 5, 7);
	addMGraphEdge(graph, 2, 3, 3);
	addMGraphEdge(graph, 2, 4, 5);
	addMGraphEdge(graph, 2, 5, 6);
	addMGraphEdge(graph, 3, 4, 4);
	addMGraphEdge(graph, 4, 5, 2);
	addMGraphEdge(graph, 4, 6, 8);
	addMGraphEdge(graph, 5, 6, 9);
}

void test01() {
	MGraph graph;
	EdgeSet *edges;
	EdgeSet *result;

	setupMGraph(&graph, 0);
	edges = malloc(sizeof(EdgeSet) * graph.edgeNum);
	if (edges == NULL) {
		return;
	}
	initEdgeSet(&graph, edges);
	sortEdgeSet(edges, graph.edgeNum);

	result = malloc(sizeof(EdgeSet) * (graph.nodeNum - 1));
	if (result == NULL) {
		free(edges);
		return;
	}
	int sum = KruskalMGraph(edges, graph.edgeNum, graph.nodeNum, result);
	for (int i = 0; i < graph.nodeNum - 1; i++) {
		printf("edge %d: <%s> --- <%d> ---- <%s>\n", i + 1,
			graph.vex[result[i].begin].show, result[i].weight, graph.vex[result[i].end].show);
	}
	printf("sum = %d\n", sum);
	free(result);
	free(edges);
}

//test02() «primÀ„∑®
void test02() {
	MGraph graph;
	EdgeSet *result;
	int sumWeight = 0;

	setupMGraph(&graph, INF);
	result = malloc(sizeof(EdgeSet) * (graph.edgeNum - 1));
	if (result == NULL) {
		return;
	}
	sumWeight = PrimMGraph(&graph, 2, result);
	printf("sumWeight = %d\n", sumWeight);
	for (int i = 0; i < graph.nodeNum - 1; ++i) {
		printf("edge %d: <%s> ---- <%d> ---- <%s>\n", i + 1,
			graph.vex[result[i].begin].show, result[i].weight,
			graph.vex[result[i].end].show);
	}
}

int main() {
	test01();
	test02();
	return 0;
}