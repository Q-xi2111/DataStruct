#include "stdio.h"
#include "stdlib.h"
#include "Swapsort.h"


void Bubblesort_Version_1(SortTable *table){
    //有n个元素，排列n-1即可
    for(int SortTimes=0;SortTimes<table->length-1;SortTimes++){
        //第一次排列范围[0,n-1),第二次排列范围[0,n-2),......
        for(int i=0;i<table->length-1-SortTimes;i++){
            //注意排序值为左小右大
            if(table->data[i+1].key<table->data[i].key){
                swapElement(&table->data[i+1],&table->data[i]);
            }
        }
    }
}


void Bubblesort_Version_2(SortTable *table){
    for(int SortTimes=0;SortTimes<table->length-1;SortTimes++){
        int NoSwap=1;
        for(int i=0;i<table->length-1-SortTimes;i++){
            if(table->data[i+1].key<table->data[i].key){
                swapElement(&table->data[i+1],&table->data[i]);
                NoSwap=0;
            }
        }
        if(NoSwap){
            break;
        }
    }
}

//检验发现版本三优于版本1，2
void Bubblesort_Version_3(SortTable * table){
    //使用do while进行实现
    int end_pos=0;                           //end_pos指向最后一次排序的地方，如果end_pos=0,那么说明排序进行完成
    int n=table->length;
    do{
        end_pos=0;                          //每次进入循环都要初始end_pos，防止程序卡死，因为不进行交换之后end_pos不会改变
        for(int pos=0;pos<n-1;pos++){
            if(table->data[pos].key>table->data[pos+1].key){
                swapElement(&table->data[pos],&table->data[pos+1]);
                end_pos=pos+1;              //一定注意是+1，因为下标为pos+1才能保证比前面的大
            }
        }
        n=end_pos;                          //更新end_pos,之后遍历的范围就是[0,n-1]
    }while(end_pos>0);                      
}

//接下来进行快速排序,使用递归实现
/*
    @解释实现框架
    @1.第一步实现对一个区间里面找到犄点的位置(任选一个元素),并且返回
    @2.递归的主程序，参数设置为排序的区间（起点+终点下标）
*/

//返回犄点位置
static int partition(SortTable *table,int start_pos,int end_pos){
    if(start_pos>=table->length || end_pos >=table->length){
        return -1;                                              //进行错误判断，其实也没必要，自己设计的内部函数应该不会调错
    }
    //默认第一个值为目标
    int pivot=start_pos;
    int left=start_pos;                         
    int right=end_pos;                  //left,right相当于左右指针
    while(left!=right){

        //跟pivot下的值比较，大于table->data[pivot].key的放在右边，小于的放在左边
        /*
            很关键的一个点，就是先遍历右边再遍历左边
            比如说[10,9,11,12],如果先遍历左边left会停留在下标为2的位置，而right一直向左走，知道left==right
            此时应为left=right,不进行交换，直接swap(pivot,left)，此时变成了[11,9,10,12]，导致排序错误
        */
        while(left<right && table->data[right].key>table->data[pivot].key) right--;           //此时找到右边小于pivot的值
        while(left<right && table->data[left].key<=table->data[pivot].key) left++;            //当while终止时，此时left下标下的值大于pivot的值

        //交换此时left,right下的元素
        if(left<right){                 //要判断是不相等的情况，如果相等，相当于找到了犄点了
            swapElement(&table->data[left],&table->data[right]);
        }   
    }
    //最后left与right相遇，交换left与pivot的下标值(因为pivot取自第一个元素)
    swapElement(&table->data[left],&table->data[pivot]);
    return left;
}

//接下来实现快速排序
static void quicksort_(SortTable *table,int left,int right){
    if(left>=right){
        return ;            //基本情况
    }
    int pivot=partition(table,left,right);            //找到犄点，中间值，在partition中就是实现了排序
    quicksort_(table,left,pivot-1);
    quicksort_(table,pivot+1,right);
}

//统一接口
void QuickSort(SortTable *table){
    quicksort_(table,0,table->length-1);
}



