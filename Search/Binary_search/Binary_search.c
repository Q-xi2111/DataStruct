#include "stdio.h"
#include "stdlib.h"
#include "Binary_search.h"

//规定二分查找的范围为[0,n]，如果返回-1表明失败
int binarySearch(Element *arr,int number,Element target){
    int left=0;
    int right=number-1;                 //下标范围为[0,n-1]
    while(left<=right){                 //注意left可以等于right，我们的范围为闭区间
        int mid=(right-left)/2+left;    //(right+left)/2也可以，但是如果数据过多回造成越界
        if(arr[mid]<target){
            left=mid+1;
        }else if(arr[mid]>target){
            right=mid-1;
        }else{
            return mid;
        }
    }
    return -1;
}

int normal_Search(Element *arr,int number,Element target){
    for(int i=0;i<number;i++){
        if(arr[i]==target){
            return i;               //返回下标
        }
    }
    return -1;
}