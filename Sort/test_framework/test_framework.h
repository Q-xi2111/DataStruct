#ifndef __TEST_FRAMEWORK_H__
#define __TEST_FRAMEWORK_H__



//这个文件为以后测试各类排序算法做准备,测试时间

typedef int Keydate;            //排序的数据类型

/*
    *@key：排序的依据
    *@date:数据中的其它元素
    *@我们主要以int类型为依据，date初始化的时候设置为NULL
*/
typedef struct {
    Keydate key;
    void *Element_data;     
}Element;

//定义排序表
typedef struct 
{
    Element *data;              //存放数据的首地址
    int length;                 //记录数据的大小
}SortTable;

//标记是否sort成功,failed为0,success为1
typedef enum sortStatus{failed,success} sortStatus;

//交换数据
void swapElement(Element *a,Element *b);

/*
    *产生一个随机数表
    *@n：表示产生数据的大小
    *@low:数据的最小值
    *@max：数据的最大值
*/
SortTable *generateRandomDataTable(int n,int low,int max);

/*
    *产生一个线性表，随机交换其中的数据
    *@n:数据大小
    *@swaptimes:随机交换的次数
*/
SortTable *generateLinearDataTable(int n,int swaptimes);

//复制数据表，在统一数据样本下才能相互比较算法优劣
SortTable *copySortTable(SortTable *old);
//删除数据表
void releaseSortTable(SortTable *table);

//定义sortHander，定义排序使用的函数
typedef void (*sortHander)(SortTable *);

/*
    *最关键的测试函数
    *@Sortname：测试算法的名称
    *@sort:测试算法的函数
    *@table:要处理的数据表
*/
void testSort(const char *Sortname,sortHander sort,SortTable *table);

#endif