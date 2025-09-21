#ifndef __ArrayQueue_H__
#define __ArrayQueue_H__
#include "common.h"
#define MaxSize 5
typedef struct{
    int head;
    int rear;
    int data[MaxSize];
}ArrayQueue;

void InitArrayQueue(ArrayQueue *queue);
int delArrayQueue(ArrayQueue *queue,Element *e);
int addArrayQueue(ArrayQueue *queue,Element e);
void shownum_Queue(const ArrayQueue *queue);
#endif