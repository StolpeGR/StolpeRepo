#include "rover.h"


int main(int argc, char *argv[]) {
    argc--; argv++; // *argv = --mode=MODE | if given 
    if(argc > 0) {
        if(!strcmp(*argv, "--mode=recurse")) {
            int i = 1, j = 1, flag;
            getValues();
            flag = recurse(&i, &j);
            printf("thsi is it\n");
            printf("Maximum number of samples to pick up is: %d\n", flag);
            printf("Hello?\n");
        }
        else if(!strcmp(*argv, "--mode=memoize")) {
            printf("memoize\n");
        }
        if(!strcmp(*argv, "--mode=dp")) {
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