#include "insert_sort.h"
#include "stdio.h"

int main(){
    int n=100000;                //先定义元素的数量
    //检验insertsort的时间复杂度为O(n*n)
    SortTable *table=generateRandomDataTable(n,100,59260);
    SortTable *copytable=copySortTable(table);
    testSort("InsertSort",insert_sort,table);
    testSort("ShellSort",shell_sort,copytable);
    releaseSortTable(table);
    releaseSortTable(copytable);
    return 0;
}