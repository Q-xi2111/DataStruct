#include "stdio.h"
#include "stdlib.h"
#include "time.h"
#include "string.h"
#include "test_framework.h"



void swapElement(Element *a,Element *b){
    Element tmp=*a;
    *a=*b;
    *b=tmp;
}

static SortTable * create_empty_table(char * table_name,int n){
    SortTable *table = malloc(sizeof(SortTable));
	if (table == NULL) {
		fprintf(stderr, "%s create failed!\n",table_name);
		return NULL;
	}
	table->data = malloc(sizeof(Element) * n);
	if (table->data == NULL) {
		fprintf(stderr, "Element malloc failed!\n");
		free(table);
		return NULL;
	}
	table->length = n;
    for(int i=0;i++;i<n){
        table->data->Element_data=NULL;                             //设置为空，保证结构的完整性
        table->data[i].key=0;
    }
    return table;
}

SortTable *generateRandomDataTable(int n,int low,int max){
    SortTable * table=create_empty_table("RandomDataTable",n);
    //接下来为table赋值
    srand(time(NULL));
    for(int i=0;i<n;i++){
        table->data[i].key=(rand()%(max-low+1))+low;
    }
    return table;
}

SortTable *generateLinearDataTable(int n,int swaptimes){
    SortTable * table=create_empty_table("LinearDataTable",n);
	for (int i = 0; i < n; ++i) {
		table->data[i].key = i;
	}
    //接下来随机交换n次
    srand(time(NULL)+1);
    for(int i=0;i<swaptimes;i++){
        //得到0~n-1的下标
        int pos1=rand()%n;
        int pos2=rand()%n;
        swapElement(&table->data[pos1],&table->data[pos2]);
    }
    return table;
}

SortTable *copySortTable(SortTable *old){
    SortTable *table = (SortTable *) malloc(sizeof(SortTable));
	table->length = old->length;
	table->data = malloc(sizeof(Element) * old->length);
	for (int i = 0; i < old->length; ++i) {
		table->data[i].key = old->data[i].key;
		table->data[i].Element_data = old->data[i].Element_data;
	}
	return table;
}

void releaseSortTable(SortTable *table){
    //释放一个表，申请了两个空间
    if(table){
        if(table->data){
            free(table->data);
        }
        free(table);
    }
}

/*
    *该函数用于判断排序算法是否成功，排序值由小到大
*/
static sortStatus checkData(const SortTable *table) {
	for (int i = 0; i < table->length - 1; ++i) {
		if (table->data[i].key > table->data[i + 1].key) {
			printf("Sort Faile\n");
			return failed;
		}
	}
	return success;
}


void testSort(const char *Sortname,sortHander sort,SortTable *table){
    clock_t start=clock();
    sort(table);
    clock_t end=clock();                                                                        //计入排序的开始和结束时间
    if(checkData(table)==failed){
        printf("%s is failed\n",Sortname);
        return ;
    }
    printf("%s cost time: %fs.\n", Sortname, (double) (end - start) / CLOCKS_PER_SEC);          //转换单位为秒
}

