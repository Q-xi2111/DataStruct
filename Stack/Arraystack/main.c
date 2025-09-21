#include "stdio.h"
#include "arraystack.h"

int main(){
    //定义stack
    ArrayStack stack_test;
    Element val;
    initArrayStack(&stack_test);
    for(int i=0;i<6;i++){
        pushArrayStack(&stack_test,i+1);
    }
    printf("show:");
    while(!isempty(&stack_test)){
        val=getTopArrayStack(&stack_test);
        printf("\t%d",val);
        popArrayStack(&stack_test);
    }
    return 0;
}