#include "stdio.h"
#include "stdlib.h"
#include "heap_sort.h"


int main(){
    int n=400000;             
    SortTable *table=generateRandomDataTable(n,100,59260);
    
    testSort("Heapsort",Heapsort,table);
    // for(int i=0;i<table->length;i++){
    //     printf("%d\t",table->data[i].key);
    // }
    releaseSortTable(table);

    return 0;
}