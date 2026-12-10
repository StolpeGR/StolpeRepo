#include "rover.h"


int main(int argc, char *argv[]) {
    argc--; argv++; // *argv = --mode=MODE | if given 
    if(argc > 0) {
        if(!strcmp(*argv, "--mode=recurse")) {
            char **array = getValuesArray();
            extern int rows, columns; //https://stackoverflow.com/questions/6792930/how-do-i-share-a-global-variable-between-c-files
            printf("Maximum number of samples to pick up is: %d\n", recurse(array, rows, columns));
            free(array);
        }
        else if(!strcmp(*argv, "--mode=memoize")) {
            printf("memoize\n");
        }
        else if(!strcmp(*argv, "--mode=dp")) {
            printf("dp\n");
        }
        else {
            fprintf(stderr, "Usage: ./rover [--mode=recurse|memoize|dp]\n");
            return 1;
        }
    }
    else if (argc == 0) {
        printf("It's up to me!\n");
    }
    else {
        fprintf(stderr, "Usage: ./rover [--mode=recurse|memoize|dp]\n");
        return 1;
    }
    return 0;
}
