#include "rover.h"

/*int knownLoop(int character) {
    while(1) {
        if(character == '\r' || character == '\t' || character == '\n' || character == ' ') character = getchar();
        else break;
    }
    return character;
}*/


void noDotOrS(int character) {
    if(character != '.' && character != 'S') {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
}




int rows, columns;

void getValues() {
    int ch;
    if((ch = scanf("%d", &rows)) != 1 || ch < 0) {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
    ch = getchar(); // white character
    if((ch = scanf("%d", &columns)) != 1 || ch < 0) {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
}


int count = 0, max1_count = 0, max2_count = 0;
int recursive_calls = 0;
int ch;

unsigned int recurse(int *i, int *j) {
    int box;
    printf("hi\n");
    for(*i = 1 ; *i <= rows ; (*i)++) {
        for(*j = 1 ; *j <= columns ; (*j)++) {
            if(*i == 1 && *j == 1) {
                ch = getchar(); //νέα σειρά
                box = getchar();
                printf("%d", box);
                while(1) {
                    if(box == '\t' || box == ' ' || box == '\r' || box == '\n') box = getchar();
                    else break;
                }
                noDotOrS(box);
                printf("papapdooo\n");
                if(recursive_calls == 0 && box == 'S') {
                    max1_count++; max2_count++;
                    count++;
                    printf("%d\n", count);
                }
                else if(recursive_calls > 0 && box == 'S') {
                    max1_count++; max2_count++;
                    count++;
                    return 0;
                }
                else continue;
                
            }
            else if(*i == 1 && *j > 1 && *j <= columns) {
                box = getchar();
                 while(1) {
                    if(box == '\t' || box == ' ' || box == '\r' || box == '\n') box = getchar();
                    else break;
                }
                noDotOrS(box);
                if(box == 'S') {
                    max1_count++;
                    count++;
                }
                int next = *j - 1;
                int *k = &next; // αν δεν βάλουμε pointer k συνέχεια θα χάνεταο η πληοροφορία του *j
                recursive_calls++;
                printf("%d\n", count);
                printf("maybe here?\n");
                recurse(i, k);
            }
            else if(*j == 1 && *i > 1 && *i <= rows) {
                box = getchar();
                while(1) {
                    if(box == '\t' || box == ' ' || box == '\r' || box == '\n') box = getchar();
                    else break;
                }
                noDotOrS(box);
                if(box == 'S') {
                   max2_count++;
                    count++;
                }
                int next = *i - 1;
                int *k = &next;
                recursive_calls++;
                recurse(i, k);
            }
            else if(*i > 1 && *i <= rows && *j > 1 && *j <= columns) {
                box = getchar();
                while(1) {
                    if(box == '\t' || box == ' ' || box == '\r' || box == '\n') box = getchar();
                    else break;
                }
                noDotOrS(box);
                if(box == 'S') count++;
                int nexti = *i - 1;
                int nextj = *j - 1;
                int *k = &nexti;
                int *r = &nextj;
                if(max1_count > max2_count) recurse(i, k);
                else recurse(r, j);
            }
        }
    }
    return count;
}