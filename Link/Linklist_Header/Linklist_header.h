#ifndef __LINKLIST_HEADER_H__
#define __LINKLIST_HEADER_H__
typedef int Element_t;

typedef struct node{
    Element_t val;
    struct node *next; 
}_node;

typedef struct head{
    _node *head;
    int capacity;
}HeadList;

void Init_HeadList(HeadList *table);
int insert_head(HeadList *table,Element_t val);
int destroy_Link(HeadList *table);
void show_head(const HeadList *table);
int insert_Link(HeadList *table,int pos,Element_t val);
#endif
