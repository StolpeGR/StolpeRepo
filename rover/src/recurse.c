#include "rover.h"


void noDotOrS(int box) {
    if(box != 'S' && box != '.') {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
}



int rows, columns;

char** getValuesArray() {
    int ch, i, j, box;
    if((ch = scanf("%d", &rows)) != 1 || ch < 0) {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
    ch = getchar(); // white character
    if((ch = scanf("%d", &columns)) != 1 || ch < 0) {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
    ch = getchar(); //white character
    char **array;
    array = malloc(rows*sizeof(char*));
    for(i = 1 ; i <= rows ; i++) {
        array[i] = malloc(columns*sizeof(char));
        for(j = 1 ; j <= columns ; j++) {
            box = getchar();
            while(1) {
                if(box == '\t' || box == '\r' || box == '\n' || box == ' ') box = getchar();
                else break;
            }
            noDotOrS(box);
            array[i][j] = box;
        }
    }
    return array;
}



int recurse(char **array, int i, int j) {
    if(i == 1 && j == 1) {
        if(array[1][1] == 'S') return 1;
        return 0;
    }
    else if(i == 1 && j > 1 && j <= columns) {
        if(array[1][j] == 'S') return recurse(array, i , j-1) + 1;
        return recurse(array, i, j-1);
    }
    else if(j == 1 && i > 1 && i <= rows) {
        if(array[i][1] == 'S') return recurse(array, i-1, j) + 1;
        return recurse(array, i-1, j);
    }
    else {
        int max1 = recurse(array, i, j-1);
        int max2 = recurse(array, i-1, j);
        if(max1 > max2) {
            if(array[i][j] == 'S') return max1 + 1;
            return max1;
        }
        if(array[i][j] == 'S') return max2 + 1;
        return max2;
    }
}