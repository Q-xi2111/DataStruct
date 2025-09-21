#include "stdio.h"
#include "stdlib.h"
#include "Linklist.h"

int main(){
    Linklist_t *table=create_node_head();
    for(int i=1;i<5;i++){
        insert_head(table,i+100);
    }
    insert_head(table,800);
    insert_Link(table,1,50);
    insert_Link(table,1,50);
    printf("init: ");
    show_head(table);
    delete_val(table,100);
    printf("after: ");
    show_head(table);
    release_Link(table);
}