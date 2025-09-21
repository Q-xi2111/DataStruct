#include "stdio.h"
#include "stdlib.h"
#include "insert_sort.h"

void insert_sort(SortTable *table){
    //插入从下标为1的开始，下标为0起始作为有序区
    for(int i=1;i<table->length;i++){
        //[0,i-1]的区域为有序区
        if(table->data[i-1].key>table->data[i].key){                        //此时右边的值小于有序区里面的值，进行插入
            Element temp=table->data[i];                                    //保留要待插入的值
            int target_pos=i-1;                                             //要插入的下标，我们是在查找的过程中一步一步进行移动
            //这一步while应该很好理解，找到要插入的下标
            while(target_pos>=0 && table->data[target_pos].key>temp.key){
                table->data[target_pos+1]=table->data[target_pos];          //进行移位
                target_pos--;
            }
            //此时找到了待插入的下标target_pos,此时target_pos指向待插入位置的前一位
            table->data[target_pos+1]=temp;
            //此时完成了排序的操作
        }
    }
}

void shell_sort(SortTable *table){
    //采用{n/2,n/4,......,1}进行分组
    for(int interval=table->length/2;interval>0;interval/=2){
        //interval决定了分组的大小
        for(int Sort_times=0;Sort_times<interval;Sort_times++){
            //对每一组进行排序，Sort_times的值为该组的第一个值
            int pos=Sort_times+interval;                                                //pos表示要处理的坐标
            while(pos<table->length){
                if(table->data[pos].key<table->data[pos-interval].key){                 //比前一个小，进行处理
                    Element temp_Element=table->data[pos];                              //保留要插入的值
                    int temp_pos=pos-interval;                                          //temp_pos进行后续的操作
                    //之后就是类似于插入排序的操作了
                    while(temp_pos>=Sort_times && table->data[temp_pos].key>temp_Element.key){
                        table->data[temp_pos+interval]=table->data[temp_pos];
                        temp_pos-=interval;
                    }
                    table->data[temp_pos+interval]=temp_Element;    
                }
                pos+=interval;
            }
        }
    }
}