#include "stdio.h"
#include "ArrayQueue.h"

void test_01(){
    ArrayQueue test;
    InitArrayQueue(&test);
    for(int i=0;i<5;i++){
        addArrayQueue(&test,i+5);
    }
    Element i;
    delArrayQueue(&test,&i);
    printf("%d\n",i);
    addArrayQueue(&test,2111);
    while(delArrayQueue(&test,&i)!=-1){
        printf("%d\t",i);
    }
}

int main(){
    test_01();
    return 0;
}