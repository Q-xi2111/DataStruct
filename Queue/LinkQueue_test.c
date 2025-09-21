#include "stdio.h"
#include "stdlib.h"
#include "LinkQueue.h"

int main(){
    Queuehead * test=create_link_queue();
    for(int i=0;i<5;i++){
        add_Link_queue(test,i+100);
        add_Link_queue(test,2111);
    }
    Element i;
    while(del_LInk_queue(test,&i)!=-1){
        printf("%d\t",i);
    }
    destroy_queue(test);
}