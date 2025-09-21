#include <stdio.h>
#include "quickFind.h"
#include "common.h"
#include "quickunion.h"

void test01() {
	int n = 9;
	QuickFind * QFSet = create_QuickFind(n);
	ELement data[9];
	for (int i = 0; i < sizeof(data) / sizeof(data[0]); ++i) {
		data[i] = i;
	}
	init_QuickFind(QFSet, data, n);

	UnionQF(QFSet, 3, 4);
	UnionQF(QFSet, 8, 0);
	UnionQF(QFSet, 2, 3);
	UnionQF(QFSet, 5, 6);

	if (isSameQF(QFSet,0, 2)) {
		printf("Yes\n");
	} else {
		printf("No\n");
	}

	UnionQF(QFSet, 5, 1);
	UnionQF(QFSet, 7, 3);
	UnionQF(QFSet, 1, 6);
	UnionQF(QFSet, 4, 8);

	if (isSameQF(QFSet,0, 2)) {
		printf("Yes\n");
	} else {
		printf("No\n");
	}
}


void test02() {
	int n = 9;
	QuickUnion_set *QUSet=create_Quickunion_set(n);
	ELement data[9];
	for (int i = 0; i < sizeof(data) / sizeof(data[0]); ++i) {
		data[i] = i;
	}
	init_Quickunion_set(QUSet, data, n);

	QU_union(QUSet, 3, 4);
	QU_union(QUSet, 8, 0);
	QU_union(QUSet, 2, 3);
	QU_union(QUSet, 5, 6);

	if (isSameQU(QUSet,0, 2)) {
		printf("Yes\n");
	} else {
		printf("No\n");
	}

	QU_union(QUSet, 5, 1);
	QU_union(QUSet, 7, 3);
	QU_union(QUSet, 1, 6);
	QU_union(QUSet, 4, 8);

	if (isSameQU(QUSet,0, 2)) {
		printf("Yes\n");
	} else {
		printf("No\n");
	}

    release_Quickunion_set(QUSet);
}

int main(void){
    //test01();
    test02();
    return 0;
}