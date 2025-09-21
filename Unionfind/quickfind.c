#include "stdio.h"
#include "stdlib.h"
#include "quickfind.h"

QuickFind * create_QuickFind(int n){
    QuickFind * target=malloc(sizeof(QuickFind));
    target->data=malloc(sizeof(ELement)*n);
    target->groupID=malloc(sizeof(int)*n);
    target->n=n;
    return target;
    //不做申请空间失败的判断，节省时间
}

void release_QuickFind(QuickFind * setQF){
    if(setQF->data){
        free(setQF->data);
    }
    if(setQF->groupID){
        free(setQF);
    }
    free(setQF);
}

void init_QuickFind(QuickFind * setQF,ELement *data,int n){
    //setQF->data=data;  警醒，数组不能赋值给数组
    for(int i=0;i<n;i++){
        setQF->data[i]=data[i];
        setQF->groupID[i]=i;
    }
}

static int find_Index(QuickFind *setQF,ELement a){
    if(setQF){
        for(int i=0;i<setQF->n;i++){
            if(setQF->data[i]==a)
                return i;
        }
    }
    return -1;
}

static int find_groupID(QuickFind *setQF,ELement a){
    int Index=find_Index(setQF,a);
    if(Index==-1){
        return -1;
    }
    return Index;
}

int isSameQF(QuickFind *setQF,ELement a,ELement b){
    int aIndex=find_Index(setQF,a);
    int bIndex=find_Index(setQF,b);
    if(aIndex ==-1 || bIndex ==-1){
        return 0;
    }
    return setQF->groupID[aIndex]==setQF->groupID[bIndex];
}

void UnionQF(QuickFind *setQF,ELement a,ELement b){
    int aIndex=find_Index(setQF,a);
    int bIndex=find_Index(setQF,b);
    if(aIndex ==-1 || bIndex ==-1){
        return;
    }
    int gID=setQF->groupID[bIndex];
    for(int i=0;i<setQF->n;i++){
        if(setQF->groupID[i]==gID){
            setQF->groupID[i]=setQF->groupID[aIndex];
        }
    }
}