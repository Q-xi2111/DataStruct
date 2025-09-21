#include "stdio.h"
#include "stdlib.h"
#include "Linklist_header.h"

int main(){
    HeadList head;
    Init_HeadList(&head);
    for(int i=0;i<5;i++){
        insert_head(&head,i+100);
    }
    insert_Link(&head,0,2111);
    show_head(&head);
    destroy_Link(&head);
    return 0;
}