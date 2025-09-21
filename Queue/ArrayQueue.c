#include "ArrayQueue.h"
#include "stdio.h"

void InitArrayQueue(ArrayQueue *queue){
    queue->head=queue->rear=0;  //初始化为0；采用空栈递增实现
}

int delArrayQueue(ArrayQueue *queue,Element *e){
    if(queue->head==queue->rear){
        fprintf(stderr,"del error,queue is NUll\n");
        return -1;
    }
    *e=queue->data[queue->head];
    queue->head=(queue->head+1)%MaxSize;
    return 0;
}
int addArrayQueue(ArrayQueue *queue,Element e){
    if((queue->rear+1)%MaxSize==queue->head){
        fprintf(stderr,"Queue is full\n");
        return -1;
    }
    queue->data[queue->rear]=e;
    queue->rear=(queue->rear+1)%MaxSize;
    return 0;
}

void shownum_Queue(const ArrayQueue *queue){
    printf("queue's element has %d",(queue->rear-queue->head+MaxSize)%MaxSize);
}
