#ifndef __FUNCTION_SET__
#define __FUNCTION_SET__
#include "stdio.h"
#include "stdlib.h"
#include "string.h"

typedef struct 
{
    int *data;
    int pos;
    int capacity;
}Sqlist_table;

Sqlist_table *creat_Sqlist(int n);
int datapush(Sqlist_table * table,int data);
void release_Sqlist(Sqlist_table *table);
void showSqlist(const Sqlist_table *table);
int enlarge_capacity(Sqlist_table *table);
int delete_value(Sqlist_table *table,int index);
int insert_data(Sqlist_table *table,int index,int value);
#endif