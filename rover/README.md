# Η δικιά μου προσέγγιση για αυτό το πρόβλημα 
Ακολουθεί η έξηγηση για κάθε κομμάτι κώδικα

## Δευτερεύων συναρτήσεις 
Τα αρχεία recurse.c, memoize.c και dp.c χρησιμοποιούν το ακόλουθο format:<br>  

1) Έλεγχος για '.' ή 'S'
2) Δέσμευση πίνακα και αποθήκευση των διαστάσεων, του grid (και ένος πίνακα memory για το memoize και dp)
3) Οι συναρτήσεις recurse(), memoize(), dp()
<br>  

Ακολουθεί manual για τις συναρτήσεις<br>  

--------------------------------------------------------------------

### Manual page notDotOrS()<br>
NAME<br>  
&emsp;notDotOrs, noDotOrSmem, noDotOrSdp - έλεγχος για '.' ή 'S'<br>  


SYNOPSIS<br>  

&emsp;void noDotOrS(int );<br>  
&emsp;void noDotOrSmem(int );<br>
&emsp;void notDoOrSdp(int );<br>

DESCRIPTION<br>  
- noDotOrS()<br>
&emsp;Η συνάρτηση ουσιαστικά ελέγχει αν στο grid υπάρχει '.' ή 'S'.&Αν όχι τυπώνει στο stderr "Input error!" και επιστρέφει την τιμή 1
    
    
THE FUNCTION ITSELF<br>  
```c
    void noDotOrS(int box) {
        if(box != 'S' && box != '.') {
            fprintf(stderr, "Input error!\n");
            exit(1);
        }
    }
```
<br>

CHARACTERISTICS<br>  
&emsp;Το όρισμα πρέπει να είναι τύπου int καθώς κάθε στοιχείο του grid διαβάζεται μέσω της συνάρτησης getchar()<br>  

### Stolpe man-pages<br>  

--------------------------------------------------------------------

### Manual page getValuesArray()<br>
NAME<br>  
&emsp;getValuesArray, getValuesArraymem, getValuesArraydp - αποθήκευση των διαστάσεων και του grid<br>  

SYNOPSIS<br>  

&emsp;#include "stack.h"<br>  

     
&emsp;char** getValuesArray(void);<br>  
&emsp;char** getValuesArraymem(void);<br>
&emsp;char** getValuesArraydp(void);<br>  


DESCRIPTION<br>  
- getValuesArray()<br>
Χρησιμοποιεί τη συνάρτηση scanf() για να διαβάσει τις διαστάσεις του πίνακα και μετά δεσμεύει μνήμη στο σώρο με τη malloc() για έναν διάστατο πίνακα, επιστρέφωντας έναν poiner σε char. <br>
Η πρώτη malloc δεσμεύει rows*szieof(char*) (για την ακριβεία (rows+1)*(sizeof(char*))). Όμοια και η δεύτερη με columns (columns + 1).   

RETURN VALUE<br>  

Η getValuesArray() επιστρέφει έναν pointer σε pointer char που είναι ο πίνακας με το grid του αρχείου που έβαλε ως όρισμα ο χρήστης στο πρόγραμα.<br>
Άμα κατα την άναγνωση του πίνακα αποτύχει να διαβάσει η scanf() '.' ή 'S' τότε η συνάρτηση τερματίζει με τιμή 1<br>

PREREQUISITES<br>  

&emsp;#include <stdlib.h> - malloc() και free()<br>  
    
CHARACTERISTICS<br>  
Ένα χαρακτηριστικό της είναι οτι αρχίζει να αποθηκεύει τα δεδομένα του grid απο το 1, 1 αντί για το 0. Θα φανεί ιδιαίτερα χρήσιμο στην υλοποίηση της συνάρτησηςη για το rover ;).<br>  
    
### Stolpe man-pages<br>  

--------------------------------------------------------------------

### Man page - memArray()
NAME<br>  
&emsp;memArray() - δημιουργία αρχικοποιημένου πίνακα για memoize|dp<br>  


SYNOPSIS<br>  

&emsp;#include "rover.h"<br>  


&emsp;int **memArray(void);<br>
&emsp;int **memArraydp(void);<br>  

DESCRIPTION<br>  
- memArray()<br>
Δεσμεύει από την calloc() (rows+1)*(sizeof(int*)) bytes στην πρώτη κλήηση και έπειτα (columns+1)*(sizeof(int)) bytes<br>
calloc() γιατί αρχικοποιεί τον πινάκα (όλα τα στοιχεία είναι 0) και έτσι είναι δυνατή ο εντοπισμός πράξαεων που έχουν ήδη πραγματοποιηθεί<br>  

PREREQUISITES<br>  

&emsp;#include <stdlib.h> - calloc() και free()<br>  

THE FUNCTION ITSELF<br>  
```c
int** memArray() {
    int i;
    int **mem;
    mem = calloc((rows+1), sizeof(int*));
    for(i = 0 ; i < rows+1 ; i++) {
        mem[i] = calloc((columns+1), sizeof(int));
    }
    return mem;
}
```

RETURN VALUE<br>  
Επιστρέφει έναν pointer σε pointer int.<br>  

--------------------------------------------------------------------

### Manual page recurse()<br>  
NAME<br>  
&emsp;recurse() - αναδρομική συνάρτηση του rover<br>  

SYNOPSIS<br>  

&emsp;#include "rover.h"<br>  

&emsp;int recurse(char **array, int, int);<br>
&emsp;memoize(char **array, int **mem, int, int);<br> 

DESCRIPTION<br>  
- recurse()<br>
Για κάθε μία απο τις 4 περιπτώσεις (δυνατές τιμές του i και j) υλοποείται η μαθηματική συνάρτηση για την διαδρομή του rover. Η συνάρτηση είναι αναδρομική χωρίς να αποθηκευέι πράξεις που έχουν ήδη πραγματοποιηθεί και για αυτό η χρονική πολτπλοκότητα της είναι εκθετική!<br>  

- memoize()<br>
Ακριβώς ίδια με τη συνάρτηση recurse() με τη διαφορά ότι η memoize δέχεται εναν pointer σε pointer int στον οποίο αποθηκεύουμε όλα τα ήδη υπολογισμένα βήματα. Έτσι μειώνεται εκθετικά η χρονική πολυπλοκότητα<br>  


RETURN VALUE<br>  
Η recurse() και η memoize() μετά απο όλες τις αναδρομικές κλήσεις επιστρέφουν τον αριθμό των δειγμάτων που μάζεψε το rover ως signed integer <br>  

### Stolpe man-pages<br> 

--------------------------------------------------------------------

### Man page dp()<br>  
NAME<br>  
&emsp;dp() - bottom-up dynamic programming for rover<br>  

SYNOPSIS<br>  

&emsp;#include "rover.h"<br>  

&emsp;dp(char **array, int **mem, int, int);<br>  


DESCRIPTION<br>  
- dp()<br>
Χρησιμοποιεί δυναμικό προγραμματισμό bottom-up, δηλαδή αρχίζει από την βάση και χτίζει μέχρι το τέλος. Η βάση αποτελεί το κελή (1,1) ενώ τεστάρει μόνο την τέταρτη περίπτωση στην μαθηματική συνάρτηση του rover. Αποφεύγει πλήρως την αναδρομή, μειώνοντας εκθετικά την χρονική πολυπλοκότητα<br>  

RETURN VALUE<br>  
Επιστρέφει τον αριθμό των δειγμάτων του rover στο τέλος της διαδρομής του ως signed integer<br>  

### Stolpe man-pages<br>  

--------------------------------------------------------------------

### Man page pathArray()<br>  
NAME<br>  
&emsp;pathArray() - prints the rover's path -_-<br>  

SYNOPSIS<br>  

&emsp;#include "rover.h"

&emsp;void pathArray(char **array, int **mme, int, int);<br>  


DESCRIPTION<br>  
- pathArray()<br>
Εκτυπώνει το path που ακολούθησε το rover. Είναι αναδρομική συνάρτηση και ακολουθεί την λογική της recurse(). Χρησιμοποιεί την global μεταβλητή count και για κάθε 'S' που βρίσκει στο array στο σημείο (i,j) την επιβάλλει σε προθεματική αύξηση (count++;)

### Stolpe man-pages<br>  

--------------------------------------------------------------------

## Η συνάρτηση main 
Αξιοποιείται η σύναρτηση strcmp() από την βιβλιοθήκη string.h για να συγκρίνουμε τα input τα ορίσματα του χρήστη με τα διαθέσιμα ορίσματα στο πρόγραμμα μας.<br>
Κάθε κλήηση της malloc() ακολουθείται από την αντίστοιχη κλήση της free() για να αποδεσμεύσουμε την μνήμη από το σωρό<br>  

Αν όλα πάνε καλά το πρόγραμμα πρέπει να τερματίζει και να επιστρέφει κωδικό εξόδου 0<br>  

Αν ο χρήστη βάλει λανθασμένα η άγνωστα ορίσματα, τότε το πρόργαμμα εκτυπώνει στο stderr το μήνυμα:<br>

&emsp;Usage: ./rover [--mode=recurse|memoize|dp]<br>  

και τερματίζει με κωδικό εξόδου 1.<br>  

## Default choice when no arguments where given
Ως default επιλογή επιλέξαμε τη συνάρτηση dp() που ακολουθεί την μέθοδο του bottom-up dynamic programming.<br>
Γιατί;<br>  
Ασυμπτωτικά και η μέθοδος του dp και του memoization έχουν κατα προσέγγιση την ίδια συμπεριφόρα για χρονικλη πολυπλοκότητα, όμως για μέγαλα input το dp νικάει το memoize. Η memoize καλεί αναδρομικά τον εαυτό της. Ενώ χρησιμοποιεί πίνακα για να κρατήσει αποθηκευμένες τις πράξεις που έχει ήδη υπολογίσει, εντούτοις η αναδρομή αυτή καθ'αυτή επιβραδύνη όλη αυτή τη διαδικασίοα.<br>  
Μπορούμε να διπαιστώσουμε την διαφόρα χρόνου αν τρέξουμε το πρόγραμμα ως εξής:<br>  
```bash 
time ./rover --mode=memoize < rand1000x1000.txt
```
και έπειτα<br>  

```bash 
time ./rover --mode=dp < rand1000x1000.txt
```

## Extra 
- Παρατηρούμε ότι μέχρι ένα σημείο, για κάθε τιμή του rows, columns, στη συνάρτηση recurse δημιουργείται ένα τέλειο δυαδικό δέντρο που ως ρίζα (root) έχει την τιμή της recurse(array, mem, rows, columns) και φτάνει μέχρι το σημείο όπου i, j είναι διάφορα του 1, τα οποία αποτελούν τους κόμβους του και τα επίπεδα του.<br>  
![perfect binary tree](pbt.png)<br>  

- Θέλουμε να χρησιμοποιήσουμε τις global μεταβλητές rows και columns που δηλώσαμε στο αρχείο recurse.c και στα αρχεία memoize.c και dp.c χωρίς να τις ξαναδγλώσουμε. Πώς;<br>  

Με την εντολή extern μας δίνεται η δυνατότα να αναφερθούμε σε μεταβλητές, η δήλωση των οποίων βρίσκεται σε άλλο πηγαίο αρχείο<br>  

- Makefile exists!<br>
Με την εντολή make -r μπορείται να μεταγλωτίσετε το πρόγραμμα μου ;) 

## Πηγές
https://stackoverflow.com/questions/43298938/space-complexity-of-recursive-function4<br>
https://www.youtube.com/watch?v=9uusvK3HRk0&list=LL<br>
https://youtu.be/AUtEIJbn-k4?si=o-VxBNxs6gV_JNvU<br>
https://www.youtube.com/watch?v=e0CAbRVYAWg&list=LL&index=2<br>
https://stackoverflow.com/questions/6792930/how-do-i-share-a-global-variable-between-c-files<br>




