#include "rover.h"

void noDotOrSmem(int box) {
    if(box != 'S' && box != '.') {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
}


char** getValuesArraymem() {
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
    for(i = 0 ; i < rows+1 ; i++) {
        array[i] = malloc((columns+1)*sizeof(char));
        for(j = 0 ; j < columns+1 ; j++) {
            if(i >= 1 && j >= 1) {
                box = getchar();
                while(1) { 
                    if(box == '\t' || box == '\r' || box == '\n' || box == ' ') box = getchar();
                    else break;
                }
                noDotOrSmem(box);
                array[i][j] = box;
            }
        }
    }
    return array;
}

int** memArray() {
    int i;
    int **mem;
    mem = calloc((rows+1), sizeof(int*)); //calloc αντι για malloc καθώς έτσι μπορούμε να δόυμε σε ποιά σημεία έχουν ήδη πρσγματοποιηθεί οι αντίστοιχες πράξεςι (αν mem[i][j] !-= τότε επέστρεωε την τιμή σε εκείνο το σημείο + Aij)
    for(i = 0 ; i < rows+1 ; i++) {
        mem[i] = calloc((columns+1), sizeof(int));
    }
    return mem;
}

/*Γράψε για πλήρες δυαδικό δέμδρο*/

int memoize(char **array, int **mem, int i, int j) {
    if(i == 1 && j == 1) {
        if(array[i][j] == 'S') return 1; 
        return 0;
    }

    if(mem[i][j] != 0) return mem[i][j];

    else if(i == 1 && j > 1 && j <= columns) {
        if(array[i][j] == 'S') return mem[i][j] = memoize(array, mem, i, j-1) + 1;
        return mem[i][j] = memoize(array, mem, i, j-1);
    }
    else if(j == 1 && i > 1 && i <= rows) {
        if(array[i][j] == 'S') return mem[i][j] = memoize(array, mem, i-1, j) + 1; 
        return mem[i][j] = memoize(array, mem, i-1, j);
    }
    else {
        int max1 = memoize(array, mem, i, j-1);
        int max2 = memoize(array, mem, i-1, j);
        if(max1 > max2) {
            if(array[i][j] == 'S') return mem[i][j] = max1 + 1;
            return mem[i][j] = max1;
        }
        if(array[i][j] == 'S') return mem[i][j] = max2 + 1;
        return mem[i][j] = max2;
    }
}


int count;
/*Η δομή έιναι πρακτικά ίδια με την memoize*/


void printPath(char **array, int **mem, int i, int j) { // Χρειαζόμαστε και τον πίνακα mem καθώς μπορούμε να συγκρίνουμε σε ποιό κελή έχομυ αποθηκευεμόνο το μεγαλύτερο νούμερο 
    if(i == 1 && j > 1 && j <= columns) printPath(array, mem, i, j-1);
    else if(j == 1 && i > 1 && i <= rows) printPath(array, mem, i - 1, j);
    else if(i > 1 && i <= rows && j > 1 && j <= columns) {
        if(mem[i][j-1] >= mem[i-1][j]) printPath(array, mem, i, j-1);
        else printPath(array, mem, i-1, j);
    }
    if(i == 1 && j == 1) {
        if(array[1][1] == 'S') printf("%c(%d,%d)/%d", array[1][1], i, j, ++count);
        else printf("%c(%d,%d)/%d ", array[1][1], i , j, count);
    }
    else {
        if(array[i][j] == 'S') printf(" --> %c(%d,%d)/%d", array[i][j], i, j, ++count);
        else printf(" --> %c(%d,%d)/%d", array[i][j], i , j, count);
    } 
}
