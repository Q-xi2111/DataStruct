#ifndef __LINKLIST_H__
#define __LINKLIST_H__
//实现一个带单向节点的单向链表，实现头插法，任意位置插入法，按照某个值来删除元素，显示整个链表数据，删除整个链表
typedef int Element_t;
//定义节点结构
typedef struct node{
    Element_t val;
    struct node *next; 
}_node;
//定义表头结构
typedef struct {
    _node head;
    int count;
}Linklist_t;

Linklist_t * create_node_head(void);
int insert_head(Linklist_t *Head,Element_t val);
void show_head(const Linklist_t *Head);
int release_Link(Linklist_t *Head);
int insert_Link(Linklist_t *Head,int pos,Element_t val);
int delete_val(Linklist_t *Head,int val);
#endif