#include "stdio.h"
#include "stdlib.h"
#include "double_link.h"

Dhead test;
int main(){
    Init_double_link(&test);
    for(int i=0;i<5;i++){
        insert_prev(&test,i+100);
    }
    show_Dnode(&test);
    printf("\n=======================\n");
    for(int i=0;i<5;i++){
        insert_next(&test,i+100);
    }
    insert_next(&test,2111);
    show_Dnode(&test);
    printf("\n=======================\n");
    del_Dnode(&test,2111);
    show_Dnode(&test);
    release(&test);
}