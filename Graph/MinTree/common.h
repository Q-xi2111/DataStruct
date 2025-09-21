#ifndef __COMMON_H__
#define __COMMON_H__

//关于图的最小生成树有krusal和prim算法，两者共用的一些结构写在这个头文件中了
typedef struct{
    int weight;
    int begin;
    int end;
}EdgeSet;

#endif