#ifndef ROVER_H_
#define ROVER_H_

#include <stdio.h>
#include <stdlib.h>
#include<string.h>


char** getValuesArray(); //from recurse.c
char** getValuesArraymem(); //from memoize.c
char** getValuesArraydp(); //from dp.c
int** memArray(); //from memoize.c
void printPath(char**, int**, int, int);//from memoize.c 
void justPrint(); //from memoize.c 
int recurse(char**, int , int); //from recurse.c
int memoize(char**, int**, int, int); //from memoize.c
int** memArraydp(); //from dp.c
int dp(char**, int**); //from dp.c
extern int rows, columns; //https://stackoverflow.com/questions/6792930/how-do-i-share-a-global-variable-between-c-files

#endif