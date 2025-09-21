#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "HUffmanTree.h"

/*
    n表示寻找的n个元素
    pos1,pos2计入要寻找的最小值
*/
static int find_min_weight(const HuffmanTree tree,int n){
    int min;                            //min计入最小值
    for(int i=0;i<n;i++){               //找到最小值进行比较
        if(tree[i].parent==0){
            min=i;
            break;      
        }   
    }
    for(int i=0;i<n;i++){
        if(tree[i].parent==0 && tree[i].weight<tree[min].weight){
            min=i;                      //一一比较找到最小值
        }
    }
    return min;
}

static void handle_min_weight(HuffmanTree tree,int n,int *pos1,int *pos2){
    *pos1=find_min_weight(tree,n);
    tree[*pos1].parent=n;               //将该节点指向下标为8的节点
    *pos2=find_min_weight(tree,n);
    tree[*pos2].parent=n;               //与上述同理
}

HuffmanTree createHuffmanTree(const int *weight,int n){
    //为n个数据建立HuffmanTree,总共有2n-1和节点
    int total=2*n-1;
    //建立返回值
    HuffmanTree tree=malloc(sizeof(HuffmanNode)*total);
    memset(tree,0,total*sizeof(HuffmanNode));
    //对前n个值进行权重赋值赋值
    for(int i=0;i<n;i++){
        tree[i].weight=weight[i];
    }
    int pos1,pos2;                      //pos1,pos2用于计入前n个元素中weight最小的值
    for(int i=n;i<total;i++){
       handle_min_weight(tree,i,&pos1,&pos2); 
    //   tree[i].lChild=pos1+1;
    //   tree[i].rChild=pos2+1;         //+1的目的是让显示出来时数据更加明了，从1开始
       tree[i].lChild=pos1;
       tree[i].rChild=pos2;
       tree[i].weight=tree[pos1].weight+tree[pos2].weight;
    }
    return tree;                        //返回
}

void releaseHuffmanTree(HuffmanTree tree){
    free(tree);
}

typedef struct{
    char * str;
    int top;
}Stack;

//pos为要压缩节点的索引,返回压缩节点的数量,n为Huffman表真实元素的个数
static Stack push_node(HuffmanTree tree,int pos,int n,int * stack_num){
    Stack stack;
    stack.str=malloc(sizeof(char)*n);
    stack.top=-1; 
    int parent_pos=tree[pos].parent;
    while(parent_pos!=0){                               //头节点的parent_pos=0       
        //遵循左0右1的编码格式
        char tmp=tree[parent_pos].lChild==pos?'0':'1';
        stack.str[++stack.top]=tmp;
        pos=parent_pos;
        parent_pos=tree[pos].parent;                    //更新
    }
    stack.str[stack.top+1]='\0';                        //存放结尾
    *stack_num=stack.top+1;
    return stack;
}

static char * popstack(Stack stack){
    char *tmp=malloc(sizeof(char)*(stack.top+1));
    int num=stack.top;
    for(int i=0;i<=num;i++){
        tmp[i]=stack.str[stack.top];
        stack.top--;                                    //出栈
    }
    tmp[num+1]='\0';
    return tmp;
}

Huffmancode * createHuffmancode(HuffmanTree tree,int n){
    Huffmancode * huffmancodes=malloc(sizeof(Huffmancode)*n);
    //打算使用栈结构来规划，根据栈元素的数量为对应的huffmancode分配空间；
    int tmp;
    for(int i=0;i<n;i++){
        Stack stack_tmp=push_node(tree,i,n,&tmp);
        huffmancodes[i]=malloc(sizeof(char)*tmp);
        huffmancodes[i]=popstack(stack_tmp);
    }
    return huffmancodes;
}

void releaseHuffmancode(Huffmancode * huffmancodes,int n){
    if(huffmancodes){
        for(int i=0;i<n;i++){
            if(huffmancodes[i]){
                free(huffmancodes[i]);
            }
        }
        free(huffmancodes);
    }
}