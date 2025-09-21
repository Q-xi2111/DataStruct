#include "stdio.h"
#include "stdlib.h"
#include "Linklist.h"

Linklist_t * create_node_head(void){
    Linklist_t *Head=(Linklist_t *)malloc(sizeof(Linklist_t));
    if(Head==NULL){
        printf("创建表头失败\n");
        return NULL;
    }
    Head->count=0;
    Head->head.val=0;//表头不存在数据
    Head->head.next=NULL;
    return Head;
}

int insert_head(Linklist_t *Head,Element_t val){
    //创建一个新的节点
    _node *new_node=(_node *)malloc(sizeof(_node));
    if(Head==NULL || new_node==NULL){
        printf("add error,not head exist");
        return -1;
    }
    _node * temp=&Head->head;//temp指向头节点
    new_node->val=val;
    new_node->next=temp->next;//指向第一个元素
    temp->next=new_node;//更新第一个节点
    ++Head->count;
    return 0;
}
void show_head(const Linklist_t *Head){
    if(Head==NULL){
        return ;
    }
    const _node *head=&Head->head;            //头节点
    while(head->next){                  //直到节点为空
        printf("%d ",head->next->val);
        head=head->next;
    }
    printf("\n");
}


int release_Link(Linklist_t *Head){
    if(Head==NULL){
        return -1;
    }
    _node *head=&Head->head;//指向头节点
    _node *temp;
    while(head->next){ 
        temp=head->next;//第一个节点，如果到了最后一个节点，head->next=NULL,
        head->next=temp->next;//将head指向第二节点
        free(temp);
        Head->count--;
    }
    if(Head->head.next==NULL){
        printf("head_count:%d",Head->count);
    }
    free(Head);
    return 0;
}

int insert_Link(Linklist_t *Head,int pos,Element_t val){
    if(pos<0 || pos>Head->count){
        fprintf(stderr,"insert is invalid");
        return -1;
    }
    //创建出辅助指针
    _node *temp=&Head->head;    //指向头指针
    for(int i=0;i<pos;i++){
        //假如pos=1，辅助指针指向下标为0的位置，对于n下标，跳转n-1次，所以i<pos，i=0
        temp=temp->next;
    }
    _node *new_node=(_node *)malloc(sizeof(_node));
    if(new_node==NULL){
        printf("insert failed");
        return -1;
    }
    new_node->val=val;
    new_node->next=temp->next;
    temp->next=new_node;
    Head->count++;
    return 0;
}

int delete_val(Linklist_t *Head,int val){
    //先给出头指针
    _node *head=&Head->head;
    _node *temp=head;
    int count=0;
    while(temp->next){              //当temp->next为空时结束循环
        temp=temp->next;
        count++;
        if(temp->val==val){
            for(;count>1;count--)
            {
               //将辅助指针指向要删除元素的前结点
                head=head->next;
            }
            _node *delete_temp=head->next;
            head->next=delete_temp->next;
            free(delete_temp);
            Head->count--;
            return 0;
        }
    }
    printf("Not found element:%d\n",val);
    return -1;
}
