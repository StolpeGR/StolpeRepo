#include "rover.h"

int knownLoop(int character) {
    while(1) {
        if(character == '\r' || character == '\t' || character == '\n' || character == ' ') character = getchar();
        else break;
    }
    return character;
}


void noDotOrS(int character) {
    if(character != '.' && character != 'S') {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
}




int *rows, *columns;

void getValues() {
    int ch;
    if((ch = scanf("%d", rows)) != 1 || ch < 0) {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
    ch = getchar(); // white character
    if((ch = scanf("%d", columns)) != 1 || ch < 0) {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
}


int count = 0;

unsigned int recurse(int *i, int *j) {
    int box;
    for(*i = 0 ; i < *rows ; (*i)++) {
        for(*j = 0 ; j < columns ; (*j)++) {
            if(*i == 0 && *j == 0) {
                box = getchar();
                noDotOrS(box);
                if(box == 'S') count++;
                else continue;
            }
            else if(i == 0 && *j > 0 && *j < columns) {
                box = getchar();
                if(box == 'S') count++;
                (*j)--;
                recurse(i, j);
            }
        }
    }
}