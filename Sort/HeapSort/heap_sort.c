#include "stdio.h"
#include "stdlib.h"
#include "heap_sort.h"

//n表示数据的大小
static HeapLink * create_HeapLink(int n){
    HeapLink *heap=malloc(sizeof(HeapLink));
    if(heap==NULL){
        fprintf(stderr,"HeapLink malloc failed\n");
        return NULL;
    }
    heap->data=malloc(sizeof(Element)*(n+1));
    if(heap->data==NULL){
        fprintf(stderr,"HeapLink data malloc failed\n");
        free(heap);
        return NULL;
    }
    heap->capacity=n+1;                                     //存储是从1开始，所以分配n+1的容量
    heap->length=0;
    return heap;
}

static void release_HeapLink(HeapLink *heap){
    if(heap){
        if(heap->data){
            free(heap->data);
        }
        free(heap);
    }
}

//向上更新，此时插入一个新元素，向上更新元素
static void Heap_build_up(HeapLink *heap){
    int pos=heap->length;                                   //指向要操作的元素
    //子节点的值小于父节点，两个交换
    while(pos>1 && heap->data[pos].key<heap->data[pos/2].key){
        swapElement(&heap->data[pos],&heap->data[pos/2]);
        pos/=2;
    }
}

static void Heap_build_down(HeapLink *heap){
    int pos=1;
    while(pos*2<=heap->length){
        int NoSwap=1;
        int left=pos*2;
        int right=pos*2+1;
        int smallest=pos;               //记录最小值的下标
        if (left <= heap->length && heap->data[left].key < heap->data[smallest].key) {
            smallest = left;
        }
        //如果父节点大于左节点，此时smallest更新为左节点，再拿右结点与左节点比较，否则与父节点比较
        if (right <= heap->length && heap->data[right].key < heap->data[smallest].key) {
            smallest = right;                                                       
        }
        if(smallest!=pos){
            //此时说明发生了交换
            swapElement(&heap->data[smallest],&heap->data[pos]);
            pos=smallest;
            NoSwap=0;
        }
        if(NoSwap)  break;
    }
}

//在插入的时候需要一步一步向上比较，更新根节点保证根节点元素比子节点的小
static void Heap_insert(HeapLink *heap,Element data){
    if(heap->length>=heap->capacity)    return;             //此时数据满了
    heap->data[++heap->length]=data;                        //从下标1开始，方便理由[i/2,i,2i，2i+1]的关系
    Heap_build_up(heap);                                    //每次添加一个元素向上交换
}

//完成以上之后就是进行拿去操作了
static Element fetch_element_heap(HeapLink *heap){
    Element result=heap->data[1];          
    //向下重新构建
    heap->data[1]=heap->data[heap->length--];
    Heap_build_down(heap);
    return result;
}

/*
    *@实现堆排序有几个步骤
    *@第一步是构建堆，生成完全二叉树，因为数据要求从小到大，所以使用小顶堆
    *@第二不是拿去顶部元素（最小值）,并且重构完全二叉树
    *@注意，第一步构建的时候实际是将table中的key一个一个进行插入
*/
void Heapsort(SortTable * table){
    HeapLink * heap=create_HeapLink(table->length);
    for(int i=0;i<table->length;i++){
        Heap_insert(heap,table->data[i]);
    }
    for(int j=0;j<table->length;j++){
        table->data[j]=fetch_element_heap(heap);
    }
    release_HeapLink(heap);
}