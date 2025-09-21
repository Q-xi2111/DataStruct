#include "stdio.h"
#include "stdlib.h"
#include "BTsearch.h"

#define number 11
void test01(){
    BSTree * tree=createBSTree("ni");
    int test[number]={10,25,31,14,95,46,46,67,28,19,105};
    for(int i=0;i<number;i++){
       insertBSTree_nocursion(tree,test[i]);
    }
    inOrderBSTree(tree);
    heightBSTree(tree);
    deleteBSNode_nocursion(tree,46);
    deleteBSNode_nocursion(tree,10);
    inOrderBSTree(tree);
    printf("\nHas %d Node",tree->count);
    releaseBSTree(tree);
}



//用来测试顺序表与二叉搜索树的遍历时间比较
void test02(){

}

int main(){
    test01();
    return 0;
}