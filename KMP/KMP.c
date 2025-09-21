#include "stdio.h"
#include "stdlib.h"
#include "string.h"


/*
    第一个从最简单的朴素匹配开始
    s1为文本串，s2为匹配字符串
>>>char *s1=aabaabaaf
>>>char *s2=aabaaf
>>>int a=kmp_easy(s1,s2)
>>>a=3
*/
int kmp_easy(char *s1,char *s2){
    unsigned int i=0,j=0;
    while(i<strlen(s1) && j<strlen(s2)){
        if(s1[i]==s2[j]){
            i++;
            j++;
        }else{
            i=i-j+1;
            j=0;
        }
    }
    if(j>=strlen(s2)){
        printf("匹配成功,从下标为%d的字符开始匹配\n",i-j);
        return 1;
    }else{
        return 0;
    }
}

//输入要匹配字符串，得到next数组
static int * next_val(char *s1){
    unsigned int size_arg=strlen(s1);
    int *next=malloc(sizeof(int)*size_arg);
    unsigned int j=0,i=1;
    next[0]=0;
    while(i<size_arg){
        if(*(s1+j)==*(s1+i)){
            j++;
            next[i]=j;
        }else{
                while(j>0 && *(s1+j)!=*(s1+i))
                    j=next[j-1];
                if(*(s1+j)==*(s1+i)){
                    j++;
                    next[i]=j;
                }else{
                    next[i]=0;
                }
        }
        i++;
    }
    return next;
}

int kmp(char *s1,char *s2,int *next){
    unsigned int i=0,j=0;
    while(i<strlen(s1) && j<strlen(s2)){
        if(s1[i]==s2[j]){
            i++;
            j++;
        }else{
           if(j>0)
                j=next[j-1];
            else
                i++;
        }
    }
    if(j>=strlen(s2)){
        printf("匹配成功,从下标为%d的字符开始匹配\n",i-j);
        return 1;
    }else{
        return 0;
    }
}

int main() {
    char *s1 = "abcdefg";
    char *s2 = "higk";
    int *next = next_val(s2);
    // 打印 next 数组
    for (unsigned int i = 0; i < strlen(s2); i++) {
        printf("%d ", next[i]);
    }
    printf("\n");
    // 测试 KMP 算法
    int result = kmp(s1, s2, next);
    if (result == 0) {
        printf("匹配失败\n");
    }
    free(next);
    return 0;
}