#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "function.h"


Sqlist_table *creat_Sqlist(int n){
    Sqlist_table * table=(Sqlist_table *)malloc(sizeof(Sqlist_table)); //创建一个返回值
    if(table){                                                         //判断table是否创建成功
        table->data=(int *)malloc(sizeof(int)*n);                      
        if(table->data==NULL){                                          //判断数据空间是否创建成功
            fprintf(stderr,"Data malloc was failed");
            free(table);
            return NULL;                                                        
        }
        table->pos=0;
        table->capacity=n; 
    }
    return table;
}

int datapush(Sqlist_table * table,int data){
    if(table==NULL){
        fprintf(stderr,"table is NULL");
        return -1;
    }
    if(table->pos>=table->capacity && enlarge_capacity(table)){
        fprintf(stderr,"Data is full");
        return -1;
    }
    table->data[table->pos]=data;
    table->pos++;
    return 0;
}

void release_Sqlist(Sqlist_table *table){
    if(table){
        if(table->data){
            free(table->data);
        }
        free(table);
    }
}
void showSqlist(const Sqlist_table *table){
    for(int i=0;i<table->pos;i++){
        printf("%d\n",table->data[i]);
    }
}

int insert_data(Sqlist_table *table,int index,int value){
    if(index>table->pos ||index<0){
        fprintf(stderr,"index is invalid,error");
        return 0;
    }
    if(table->pos>=table->capacity && enlarge_capacity(table)){
        fprintf(stderr,"data is full");
        return 0;
    }
    for(int i=table->pos;i>index;i--){
        int temp=table->data[i-1];
        table->data[i]=temp;
    }
    table->data[index]=value;
    table->pos++;
    return 1;
    
}
int enlarge_capacity(Sqlist_table *table){
    int * temp=(int*)malloc(sizeof(int)*table->capacity*2);
    if(temp==NULL){                             //创建失败
        fprintf(stderr,"enlarged is failed");
        return 1;
    }
    memcpy(temp,table->data,table->pos*sizeof(int));
    table->capacity=table->capacity*2;
    free(table->data);
    table->data=temp;
    return 0;
}

int delete_value(Sqlist_table *table,int index){
    if (index>=table->pos)
    {
        fprintf(stderr,"there no data\n");
        return 0;
    }
    for(int i=index+1;i<table->pos;i++){
        table->data[i-1]=table->data[i];
    }
    table->pos--;
    return 1;
}


