#include "stdio.h"
#include "stdlib.h"
#include "LinkStack.h"

int main(){
    Stack_Link *test=creat_stack();
    for(int i=0;i<8;i++){;

        push_Stack(test,i+100);
    }
    printf("show:");
    while(test->top){
        int val;
        pop_Stack(test,&val);
        printf("\t%d",val);
    }
    release_Stack(test);
    return 0;
}