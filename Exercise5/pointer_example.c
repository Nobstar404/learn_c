#include <stdio.h>

int *f();       /* f: function returning pointer to int */
int (*pf)();    /* pf: pointer to function returning int */

void *comp();       /* comp: function returning pointer to void */ 
void (*pcomp)();    /* pcomp: pointer to function returning void */

char xa() { return 'a'; }
char xb() { return '$'; }
char (*x1[])() = { &xa, &xb };
char (*(*x())[])() { return &x1; } /* x: function returning pointer to array[] of
                                        pointer to function returning char */
char (*(*y[3])())[5];   /* y: array[3] of pointer to function returning
                            pointer to array[5] of char */

char* str1 () { return "hi lol"; }
char* str2 () { return "woilol"; }

int main()
{
    char (*pfc[])() = {xa, xb};
    printf("pfc: %c\n", pfc[1]());
    char *(*pf[])() = { str1, str2 };   /* or: char *((*pf[])())
                                            an array of function pointers returning a character pointer */
    printf("pf: %s\n", pf[1]());

    int arr[2][10] = {{ 9, 2, 3, 4, 5, 6 },
                      { 3, 1, 2, 9, 8, 6 }};
    int (*daytab)[10] = arr+1;
    int* dp = *daytab;
    printf("daytab %d\n", (*daytab)[4]);
    printf("daytab %d\n", dp[4]);

    int a = 1;
    int b = 2;
    int c = 3;
    int *day[10] = { &a, &b, &c, NULL };
    printf("day %d\n", *(*day+1));

    char (*p)() = **x();

    printf("x: %c\n", p());

    return 0;
}
