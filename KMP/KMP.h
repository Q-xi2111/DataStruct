#ifndef __KMP_H__
#define __KMP_H__

//kmp只有一个函数，就是匹配函数,还有一个辅助函数next
/*
第一个从最简单的朴素匹配开始
s1为文本串，s2为匹配字符串
*/
int kmp_easy(char *s1,char *s2);
static int sum_str(const char *s);

#endif