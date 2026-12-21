#include "rover.h"

void noDotOrSdp(int box) {
    if(box != 'S' && box != '.') {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
}

char** getValuesArraydp() {
    int ch, i, j, box;
    if((ch = scanf("%d", &rows)) != 1 || rows <= 0) {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
    ch = getchar(); // white character
    if((ch = scanf("%d", &columns)) != 1 || columns <= 0) {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
    ch = getchar(); //white character
    char **array;
    array = malloc((rows+1)*sizeof(char*));
    if(!array) return NULL;
    for(i = 0 ; i < rows+1 ; i++) {
        array[i] = malloc((columns+1)*sizeof(char));
        for(j = 0 ; j < columns+1 ; j++) {
            if(i >= 1 && j >= 1) {
                box = getchar();
                while(1) {
                    if(box == '\t' || box == '\r' || box == '\n' || box == ' ') box = getchar();
                    else break;
                }
                noDotOrSdp(box);
                array[i][j] = box;
            }
        }
    }
    return array;
}

int** memArraydp() {
    int i;
    int **mem;
    mem = calloc((rows+1), sizeof(int*));
    if(!mem) return NULL;
    for(i = 0 ; i < rows+1 ; i++) {
        mem[i] = calloc((columns+1), sizeof(int));
    }
    return mem;
}


int dp(char **array, int **mem) { // βλέπε readme ;)
    int i, j;
    for(i = 1 ; i < rows + 1 ; i++) {
        for(j = 1 ; j < columns + 1 ; j++) {
            if(mem[i][j-1] > mem[i-1][j]) {
                if(array[i][j] == 'S') mem[i][j] = mem[i][j-1] + 1;
                else mem[i][j] = mem[i][j-1];
            }
            else {
                if(array[i][j] == 'S') mem[i][j] = mem[i-1][j] + 1;
                else mem[i][j] = mem[i-1][j];
            }
        }
    }
    return mem[rows][columns];
}