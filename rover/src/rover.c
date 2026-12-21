#include "rover.h"


int main(int argc, char *argv[]) {
    argc--; argv++; // *argv = --mode=MODE | if given 
    if(argc > 0) {
        if(!strcmp(*argv, "--mode=recurse")) {
            char **array = getValuesArray();
            if(array == NULL) {
                fprintf(stderr, "Memory allocation failed\n");
                exit(1);
            }
            printf("Maximum number of samples to pick up is: %d\n", recurse(array, rows, columns));
            for(int i = 0 ; i < rows+1 ; i++) {
                free(array[i]);
            }
            free(array);
        }
        else if(!strcmp(*argv, "--mode=memoize")) {
            char **array = getValuesArraymem();
            int **mem = memArray();
            int values = memoize(array, mem, rows, columns);
            justPrint();
            printPath(array, mem, rows, columns);
            printf("\nPicked up %d samples\n", values);
            for(int i = 0 ; i < rows+1 ; i++) {
                free(array[i]);
                free(mem[i]);
            }
            free(array);
            free(mem);
        }
        else if(!strcmp(*argv, "--mode=dp")) {
            if(argc == 2 && !strcmp(argv[1],"--mode=memoize")) {
                fprintf(stderr, "Usage: ./rover [--mode=recurse|memoize|dp]\n");
                return 1;
            }
            char **array = getValuesArraydp();
            int **mem = memArraydp();
            int values = dp(array, mem);
            justPrint();
            printPath(array, mem, rows, columns);
            printf("\nPicked up %d samples\n", values);
            for(int i = 0 ; i < rows + 1; i++) {
                free(array[i]);
                free(mem[i]);
            }
            free(array);
            free(mem);
         }
        else {
            fprintf(stderr, "Usage: ./rover [--mode=recurse|memoize|dp]\n");
            return 1;
        }
    }
    else if (argc == 0) { //dp bottom up has better computation time (sometimes) check wiki ;)
        char **array = getValuesArraydp();
        int **mem = memArraydp();
        int values = dp(array, mem);
        justPrint();
        printPath(array, mem, rows, columns);
        printf("\nPicked up %d samples\n", values);
        for(int i = 0 ; i < rows + 1; i++) {
            free(array[i]);
            free(mem[i]);
        }
        free(array);
        free(mem);
    }
    else {
        fprintf(stderr, "Usage: ./rover [--mode=recurse|memoize|dp]\n");
        return 1;
    }
    return 0;
}