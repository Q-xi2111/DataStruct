#include "stdio.h"
#include "stdlib.h"
#include "LoopLink.h"

int main(){
    Loop_Head test;
    Init_Loop_Head(&test);
    for(int i=0;i<5;i++){
        insert_Loop_head(&test,i+10);
    }
    insert_Loop_anywhere(&test,2,2025);
    insert_Loop_rear(&test,2111);
    show_Looplink(&test);
    destroy_Loop_link(&test);
}