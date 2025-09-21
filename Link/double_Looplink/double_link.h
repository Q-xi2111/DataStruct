#ifndef __DOUBLE_LINL_H__
#define __DOUBLE_LINL_H__
typedef int Element_t;
typedef struct double_node{
    Element_t val;
    struct double_node *prev;
    struct double_node *next;
}Dnode,Dhead;
//初始化
void Init_double_link(Dhead *table);
//头插法，尾插法
int insert_prev(Dhead *table,Element_t val);
int insert_next(Dhead *table,Element_t val);
//删除操作
void del_Dnode(Dhead *table,Element_t val);
//show操作
void show_Dnode(Dhead *table);
//释放
void release(Dhead *table);
#endif