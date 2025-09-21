#include "stdio.h"
#include "avl_tree.h"
#include "stdlib.h"

#define number 11
void test01(){
    avl_tree * tree=createavl_tree();
    int test[number]={10,25,31,14,95,46,67,67,28,19,105};
    for(int i=0;i<number;i++){
       insertavl_tree(tree,test[i]);
    }
    heightavl_tree(tree);
    inOrderavl_tree(tree);
    delete_avltree_node(tree,67);
    printf("\n");
    inOrderavl_tree(tree);
    releaseavl_tree(tree);
}

int main(){
    test01();
    return 0;
}