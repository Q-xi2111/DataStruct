#include "function.h"
#include "stdio.h"

void test_01(){
    Sqlist_table * table=creat_Sqlist(5); //参见表头
    for(int i=0;i<table->capacity;i++){
        insert_data(table,0,100+i);
    }
    datapush(table,180);
    showSqlist(table);
    release_Sqlist(table);
}

int main(){
    test_01();
    return 0;
}