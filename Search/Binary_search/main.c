#include "stdio.h"
#include "stdlib.h"
#include "Binary_search.h"
#include "time.h"

int main() {
    int n=10000;
    int *arr=malloc(sizeof(Element)*n);
    for(int i=0;i<n;i++){
        arr[i]=++i;
    }
    if (arr == NULL) {
        return -1;
    }
    clock_t start = clock();
    for (int i = 0; i < n; i++) {
        if (binarySearch(arr, n, n + 1000) != -1) {
            printf("Find!!!\n");
            free(arr);
            return -1;
        }
    }
    clock_t end = clock();
    printf("Time binsearch taken: %f\n", (double)(end - start) / CLOCKS_PER_SEC);

    start = clock();
    for (int i = 0; i < n; i++) {
        if (normal_Search(arr, n, n + 1000) != -1) {
            printf("Find!!!\n");
            free(arr);
            return -1;
        }
    }
    end = clock();
    printf("Time normalsearch taken: %f\n", (double)(end - start) / CLOCKS_PER_SEC);

    free(arr);
    return 0;
}