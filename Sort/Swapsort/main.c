#include "stdio.h"
#include "stdlib.h"
#include "Swapsort.h"

void test_01(){
    int n=10,min=100,max=563199;
    SortTable *table=generateRandomDataTable(n,min,max);
    //SortTable *copytable=copySortTable(table);
    //testSort("Bubble_sort_version_3",Bubblesort_Version_3,table);
    testSort("Quick_sort",QuickSort,table);
    for(int i=0;i<table->length;i++){
        printf("%d\t",table->data[i].key);
    }
    free(table);
    //free(copytable);
}

int main(){
    test_01(); 
    return 0;
}