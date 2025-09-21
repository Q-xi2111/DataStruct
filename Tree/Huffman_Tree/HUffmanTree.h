#ifndef __HUFFMANTREE_H__
#define __HUFFMANTREE_H__

//使用顺序表来实现
typedef struct{
    int weight;         //权重
    int parent;         //父节点
    int lChild;         //左节点
    int rChild;         //右节点
}HuffmanNode,*HuffmanTree;

//n为数据个数，weight为n个数据的权重
HuffmanTree createHuffmanTree(const int *weight,int n);

void releaseHuffmanTree(HuffmanTree tree);

//接下来根据huffman树进行编码
typedef char * Huffmancode;

//相当于二维数组
Huffmancode * createHuffmancode(HuffmanTree tree,int n);
void releaseHuffmancode(Huffmancode * huffmancodes,int n);
#endif