#include "stdio.h"
#include "stdlib.h"
#include "HUffmanTree.h"

int main(){
    int weight[]={5,29,7,8,14,23,3,11};
    char show[]={'A','B','C','D','E','F','G','H'};
    int n=sizeof(weight)/sizeof(weight[0]);
    HuffmanTree tree=createHuffmanTree(weight,n);
    for(int i=0;i<(2*n-1);i++){
        printf("%d -- %d -- %d --%d\n",tree[i].weight,tree[i].parent,tree[i].lChild,tree[i].rChild);
    }
    Huffmancode *codes=createHuffmancode(tree,n);
    for(int i=0;i<n;i++){
        printf("%c:%s\n",show[i],codes[i]);
    }
    releaseHuffmancode(codes,n);
    releaseHuffmanTree(tree);
}
