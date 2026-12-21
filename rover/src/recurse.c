#include "rover.h"



void noDotOrS(int box) {
    if(box != 'S' && box != '.') {
        fprintf(stderr, "Input error!\n");
        exit(1);
    }
}



int rows, columns;

char** getValuesArray() {
    int ch ,i, j, box;
    if((ch = scanf("%d", &rows)) != 1 || rows <= 0) { // Με την scanf διαβάζουμε μία μία τις διαστάσεις του πίνακα και ελέγχουμε αν αυτές είναι μη αρνητικοί ακέραιοι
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
    array = malloc((rows+1)*sizeof(char*)); //είναι rows+1 (και columns+1 αντίστοιχα) καθώς αγνούμε το κελί (0,0) για πρακτικούς λόγους. Το rover πάντα ξεκινά απο το κελί (0,0)
    for(i = 0 ; i < rows+1 ; i++) {
        array[i] = malloc((columns+1)*sizeof(char));
        for(j = 0 ; j < columns+1 ; j++) {
            if(i >= 1 && j >= 1) {
                box = getchar();
                while(1) { //Λούπα που αγνοεί τους λευκούς χαρακτήρες
                    if(box == '\t' || box == '\r' || box == '\n' || box == ' ') box = getchar();
                    else break;
                }
                noDotOrS(box);
                array[i][j] = box;  
            }
        }
    }
    return array;
}



int recurse(char **array, int i, int j) {
    if(i == 1 && j == 1) {
        if(array[i][j] == 'S') return 1; // Το array[i][j] είναι το αντίστοιχο κελή Aij 
        return 0;
    }
    else if(i == 1 && j > 1 && j <= columns) {
        if(array[i][j] == 'S') return recurse(array, i , j-1) + 1;
        return recurse(array, i, j-1);
    }
    else if(j == 1 && i > 1 && i <= rows) {
        if(array[i][j] == 'S') return recurse(array, i-1, j) + 1;
        return recurse(array, i-1, j);
    }
    else {
        int max1 = recurse(array, i, j-1); 
        int max2 = recurse(array, i-1, j);
        if(max1 > max2) { // max(Ci,j-1, Ci-1,j)
            if(array[i][j] == 'S') return max1 + 1;
            return max1;
        }
        if(array[i][j] == 'S') return max2 + 1;
        return max2;
    }
}