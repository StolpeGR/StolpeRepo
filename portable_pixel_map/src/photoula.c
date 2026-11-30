#include <stdio.h>
#include <string.h>
#include <stdlib.h>


/* Ο δεδομένος τύπος της εκφώνησης για μετατροπή έγχρωμων εικονοστοιχείων 
	σε αποχρώσεις του γκρι. Χηρσιμοιποιείται εκτετεμένα στο πρόγρααμα.*/
int rgb_formula(int R, int G, int B) { 
    int answer = (((299*R) + (587*G) + (114*B)) / 1000);
    return answer;
}



int thresholdT(int max_decoding) {	//Τιμή του threshold σε περίπτωση που ο χρήστης δε δώσει όρισμα --threshold
	int T = (max_decoding + 1) / 2;
	return T;
} 




void ppm() {  // Η συνάρτηση αναφέρεται μόνο για το όρισμα --to ppm
	int ch;
	ch = getchar();
	if(ch != 'P') {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	ch = getchar();
	
	/*Δε μπορεί ο μαγικός αριθμός να είναι κάτι άλλο από 3 ή 6. 
	Δηλαδή, δεν είναι αποδεκτή η μετρατροπή από pgm ή pbm σε ppm, ανεξαρτήτως της κωδικοποίησης*/
	if(ch == '2' || ch == '5' || ch == '1' || ch == '4') {
		fprintf(stderr, "Unsupported conversion\n");
		exit(1);
	}
	int magic_digit = ch;
	
	
	
	/*Μετά τον μαγικό αριθμό, σύμφωνα με την εκφώνηση, υπάρχει λευκός χαρακτήρας. Βέβεια, μπορεί μετά απο τον/ους λεκυό/ούς χαρακτήρες να ακολουθεί και σχόλιο.
	Σκοπός, λοιπόν αυτού του βρόχου, έιναι να αγνοήσει τους λευκούς αυτούς χαρακτήρες καθώς και τα σχόλια*/
	while(1) {
		ch = getchar(); // Σε αυτήν την περίπτωση αρχίζουμε με το να διαβάσουμε τον πρώτο χαρακτήρα. Θα δούμε παρακάτω ότι σε αρκετές περιπτώσεις ο χαρακτήρας αυτός έχει ήδη διαβαστεί από προηγούμρνο κομμάτο κώδικα
		if(ch == '#') {
			while((ch = getchar()) != EOF && ch != '\n') continue;
		}
		else if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') continue;
		else break;
	}


	// Έπειτα, θέλουμε να καταλήξουμε σε πλάτος, ύψος και max αριθμούς που είναι ακέραιοι και όχι ASCII χαρακτήρες.


	int count = 0;
	int width = 0;
	while(ch >= '0' && ch <= '9') {

		/* π.χ. για width = 37, διαβάζουμε τον πρώτο χαρακτήρα, ο οποίος είναι μεταξύ των κωδικλων ASCII των '0' και ΄9΄και έπειτα έχομυε:
			width = 0*10 + 51 - 48 => width = 3, count = 1. Ξανά η ίδια διαδικασία: width = 3 * 10 + 55 - 48 = 30 + 7 = 37, count = 2*/
		width = width*10 + (ch - '0');  
		count++;
		ch = getchar();
	}
	if(count == 0) { // Άμα δεν υπάχρει ο αριθμός που ψάχνουμε, τότε το count = 0 και άρα το πρόγραμμα τερματίζει με exit code 1.
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	count = 0;


	/*Το πλάτος και το ύψος διαχορίζονται με έναν λευκό χαρακτήρα. Παρατηρούμε ότι ο βρόχος θυμίζει αρκετά τον προηγούμενο, με τη διαφορά ότι,
	δεν καλούμε αρχικά την getchar(). Ο πρώτος χαρακτήρας διαβάζεται από το τελευταίο κάλεσμα της getchar() στο προηγούμενο κομμάτι κώδικα.
	Αυτός ο βρόχος παίζει σημαντικό ρόλο στο πέρασμα των ppm to ppm copy και asci ppm drops comments*/

	while(1) {
		if(ch == '#') {
			while((ch = getchar()) != EOF && ch != '\n') continue;
		}
		else if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
		else break;
	}


	// Η ίδια φιλοσοφία με το witdh 

	int height = 0;
	while(ch >= '0' && ch <= '9') {
		height = height*10 + (ch - '0');
		count++;
		ch = getchar();
	}
	if(count == 0) {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	count = 0;



	while(1) {
		if(ch == '#') {
			while((ch = getchar()) != EOF && ch != '\n') continue;
		}
		else if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
		else break;
	}


	// Ξανά το ίδιο

	int max = 0;
	while(ch >= '0' && ch <= '9') {
		max = max*10 + (ch - '0');
		count++;
		ch = getchar();
	}
	if(count == 0 || max > 255 || max == 0){ // Η πρϋπόθεση για το αν το max > 255, μπορεί να αντληθεί από την εκφώνηση η οποία λέει: Συνήθως, αλλά όχι πάντοτε, οι αριθμοί αυτοί είναι μη προσημασμένοι ακέραιοι του ενός byte, δηλαδή κυμαίνονται από 0 έως 255
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	count = 0;


	/*O παρακάτω κώδικας αποτελεί την ουσία της συάρτησης αυτής. Χωρζίζουμε σε περιπτώσεις, ανάλογα με την τιμή του μαγικού αριθμού.
	Σε αυτήν την φάση, υπάρχουν μόνο δύο περιπτώσεις, που είναι η αντιγραφή είτε binary είτε ascii.*/


	// Binary κωδικοποίηση
	if(magic_digit == '6') {
		int R;
		int G;
		int B;
		ch = getchar();

		/*Αναφέρεται στην εκφώνηση ότι "Ένας μοναδικός λευκός χαρακτήρας στην περίπτωση δυαδικής κωδικοποίησης". Όμως, το τελεύταιο κάλεσμα της getchar() από το προηγούενο
		κομμάτι κώδικα, έχει ήδη διαβάσει αυτόν τον χαρακτήρα. Συνεπώς αμ με την παραπάνω κλήση της getchar() επιστραφεί οποιοσδήποτε λευκός χαρακτήρας, τότε πρέπει να τερματίσει το πρόγραμμα με τιμή εξόδου 1.*/
		if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') { 
			fprintf(stderr, "Input error!\n");
			exit(1);
		}
		else R = ch;
		printf("P6\n");
		printf("%d %d\n", width, height);
		printf("%d\n", max);
		
		
		/*Στην δυαδική κωδικοποίηση, κάθε χρώμα ενός εικονοστοιχείου έιναι 1 byte. Για αυτό καλούμε τρεις φορές τη φορά την getchar(), για κάθε χρώμα R, G και B.*/
		for(int i = 1 ; i <= width*height ; i++) { // Width * height, δηλαδή όσα έιναι και τα εικονοστοιχεία ενός πίνακα.
			//int R = getchar(); Έχουμε ήδη καλέσει την getchar() πάνω.
			G = getchar();
			B = getchar();
			if(R == EOF || G == EOF || B == EOF || R > max || G > max || B > max) { // Εκτός απο την τιμή του EOF που δεν πρέπει να έχουν τα χρώματα (για προφανές λόγους), έτσι δεν πρέπει και να ξεπερνάνε και τπν μέγιστο αριθμό κωδικοποιήσης max.
				fprintf(stderr, "Input error!\n");
				exit(1);
			}
			
			/*Μέσω της putchar, μπορούμε με ευκολία να εκτυπώσουμε 1 byte τη φορά. 
			Στην προκειμένη περίπτωση μας συμφέρει, καθώς κάθε χρώμα καταλαμβάνει 1 byte αυτό καθ' αυτό.*/

			putchar(R);
			//putchar(' ');
			putchar(G);
			//putchar(' ');
			putchar(B);
			//putchar(' ');
			R = getchar();
		}
	}

	// Κωδικοποίηση σε μορφή κειμένου
	else if(magic_digit == '3') {
		printf("P3\n");
		printf("%d %d\n", width, height);
		printf("%d\n", max);
		
		// Χρησιμοποιούμε nested loop, καθώς για κάθε βήμα του πρώτου, υπάρχουν τρία χρώματα για κάθε εικονοστοιχείο.
		for(int i = 1 ; i <= width*height ; i++) {

			 /*Αρχικοποιούμε έναν πίνακα με μέγθος 3 (Μία θέση για καθέ χρώμα). Επιθυμούμε, κάθε φορά που τρέχει ο βρόχος, δηλαδή ανά βήμα, 
			 να αποθηκεύουμε ένα εικονοστοιχείο τη φορά.*/
			int rgb_array[3] = {0}; 
			for(int j = 1 ; j <= 3 ; j++) {
				
				
				// Η γνωστή από πριν λούπα
				while(1) {
					if(ch == '#') {
						while((ch = getchar()) != EOF && ch != '\n') continue;
					}
					else if (ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
					else break;
				}

				/* Ίδια ακριβώς προσέγγιση όπως και στο width, height και max. Μετατρέπουμε τα τρία χρώματα ενός εικονοστοιχείου σε ακέραιο τη φορά.
				 σε κάθε βήμα καλείται η getchar(), διαβάζοντας 1 byte τη φορά,*/
				int rgb_color = 0;
				while(ch >= '0' && ch <= '9') {
					rgb_color = rgb_color*10 + (ch - '0');
					count++;
					ch = getchar();
				}
				if(count == 0 || rgb_color > max) {
					fprintf(stderr, "Input error!\n");
					exit(1);
				}
				rgb_array[j-1] = rgb_color;
			}
			printf("%d %d %d\n", rgb_array[0], rgb_array[1], rgb_array[2]);
		}
	}
}






void convert_ppm_to_pgm() { // Η συνάρτηση αναφέρεται μόνο για όρισμα --to pgm. 
	
	// Μέχρι και το max, η συνάρτηση είναι πρακτικά ίδια με την ppm.
	
	int ch;
	ch = getchar();
	if(ch != 'P') {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	ch = getchar();
	if(ch == '1' || ch == '4') { // Αν πάει και βάλει ο χρήστης εικόνα pbm ενώ έβαλε πριν όρισμα --to pgm τότε είναι λάθος για τον λόγο που αναφλεραμε στο πάνω σχόλιο
		fprintf(stderr ,"Unsupported conversion\n");
		exit(1);
	}
	if(ch != '3' && ch != '6' && ch != '5' && ch != '2') {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	int magic_digit = ch;
	while(1) {
		ch = getchar();
		if(ch == '#') {
			while((ch = getchar()) != EOF && ch != '\n') continue;
		}
		else if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') continue;
		else break;
	}




	int count = 0;
	int width = 0;
	while(ch >= '0' && ch <= '9') {
		width = width*10 + (ch - '0');
		count++;
		ch = getchar();
	}
	if(count == 0) {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	count = 0;







	while(1) {
		if(ch == '#') {
			while((ch = getchar()) != EOF && ch != '\n') continue;
		}
		else if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
		else break;
	}








	int height = 0;
	while(ch >= '0' && ch <= '9') {
		height = height*10 + (ch - '0');
		count++;
		ch = getchar();
	}	
	if(count == 0) {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	count = 0;




	
	while(1) {
		if(ch == '#') {
			while((ch = getchar()) != EOF && ch != '\n') continue;
		}
		else if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
		else break;
	}





	int max = 0;
	while(ch >= '0' && ch <= '9') {
		max = max*10 + (ch - '0');
		count++;
		ch = getchar();
	}
	if(count == 0) {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	count = 0;
	if(max > 255 || max == 0) {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}



	/*Για αυτή την συνάρτηση οι περιπτώσεις μεγαλώνουν. 
	Τώρα μπορούν να γίνου μετατροπές απο ppm σε pgm και αντιγραφή pgm εικόνων, ανεξαρτήτως κωδικοποίησης.*/


	//Περίπτωση όπου ο χρήστης εισαγάγει Binary ppm εικοόνα
	int gray_colors = 0;
	if(magic_digit == '6') {
		
		/*Πρέπει να βεβαιωθούμε ότι το τελευταίο κάλεμσα της getchar() 
		στο προηγούμενο μέρος του κώδικα, διαβάστηκε λευκός χαρακτήρας, σύμφωνα με την εκφώνηση.*/
		if(ch != '\r' && ch != '\t' && ch != ' ' && ch != '\n') {
			fprintf(stderr, "Input error!\n");
			exit(1);
		}

		// Το ίδιο σκεπτικό όπως και με το copy ppm binary της συνάρτησης ppm.
		printf("P5\n");
		printf("%d %d\n", width, height);
		printf("%d\n", max);
		for(int i = 1 ; i <= height*width ; i++) {
			int R = getchar();
			int G = getchar();
			int B = getchar();
			if(R == EOF || G == EOF || B == EOF || R > max || G > max || B > max ) {
				fprintf(stderr, "Input error!\n");
				exit(1);
			}

			// Η μόνη διαφόρα είναι ότι τώρα χρησιμοποιούμε και την συνάρτηση που περιέχει τον τύπο για τα γκρι χρώματα.
			else {
				gray_colors = rgb_formula(R, G, B);
				putchar(gray_colors); 
			}
		}
	}

	// Περίπτωση όπου ο χρήστης εισαγάγει ASCII ppm εικόνα.
	else if(magic_digit == '3') {
		while(1) { // Στην εκφώνηση αναφέρεται ότι: "...ή λευκό διάστημα στην περίπτωση κωδικοποίησης σε μορφή κειμένου". Για αυτό και η εμφάνιση της γνωστής λούπας.
			if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
			else break;
		}
		printf("P2\n");
		printf("%d %d\n", width, height);
		printf("%d\n", max);
		
		// Ίδια ακριβώς προσέγγιση όπως και με το copy ppm ascii της συνάρτησης ppm.
		for(int i = 1 ; i <= width*height ; i++) {
			int rgb_array[3] = {0};
			for(int j = 1 ; j <= 3 ; j++) {
				while(1) {
					if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
					else break;
				}
				int rgb_color = 0;
				// int rgb_array[3] = 0; δε μπορώ να τον χρησιμοποιήσω αργότρεα στον κώδικα. Για αυτό τον αρχικοποίησα από πριν. 
				while(ch >= '0' && ch <= '9') {
					rgb_color = rgb_color*10 + (ch - '0');
					count++;
					ch = getchar();
				}
				if(count == 0 || rgb_color > max) {
					fprintf(stderr, "Input error!\n");
					exit(1);
				}
				count = 0;
				rgb_array[j-1] = rgb_color;
			}
			gray_colors = rgb_formula(rgb_array[0], rgb_array[1], rgb_array[2]);
			printf("%d\n", gray_colors);
		}
	}

	// Περίπτωση copy pgm ascii.
	else if(magic_digit == '2') {
		while(1) { // Ίδια ακριβώς προσέγγιση όπως και πριν.
			if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
			else break;
		}

		printf("P2\n");
		printf("%d %d\n", width, height);
		printf("%d\n", max);
		for(int i = 1 ; i <=  height*width ; i++) {
			while(1) { // Οι χαρακτήρες/pixels χωρίζονται με κενά όπως αναφέρει η εκφώνηση. Για αυτό ξανά χρησιμοποιήσσαμε το γνωστό βρόχο.
				if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
				else break;
			}

			/* Ίδια ακριβώς προσέγγιση όπως και στο copy ppm ascii. Αυτή τη φορά όμως ένα pixel αποτελείται από ένα νούμερο και όχι
			 	από τρία. Για αυτό δεν χρησιμοποιόυμε nested loop όπως στην περίπτωση με το ascii ppm */
			int g_color = 0;
			while(ch >= '0' && ch <= '9') { 
				g_color = g_color*10 + (ch -'0');
				count++;
				ch = getchar();
			}
			if(count == 0 || g_color > max) {
				fprintf(stderr, "Input error!\n");
				exit(1);
			}
			count = 0;
			printf("%d\n", g_color);
		}
		
		/*Με το παρακάτω κομμάτι κώδικα, περνάμε και το τεστ "More ASCII data than width*height. Μετά το διάβασμα του τελευταίου αριθμού του τελευταλιου pixel, 
		ελέγχουμε την περίπτωση να υπάρχουν και άλλοι λευκοί χαρακτήρες. Μέσω του βρόχου τους προσπερνάμε. Αν, όμως η getchar() συνεχίσει να διαβάζει χαρακτήρες αντί για EOF,
		τότε είναι που έχουμε παραπάνω δεδομένα απο όσα θα έπρεπε να έιχαμε. Έτσι το πρόγραμμα τερματίζει με κωδικό εξόδου 1.*/

		while(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar(); 
		if(ch != EOF) {
			fprintf(stderr, "Input error!\n");
			exit(1);
		}
	}

	// Περίπτωση copy pgm binary
	else if(magic_digit == '5') {
		while(1) {
			if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
			else break;
		}
		printf("P5\n");
		printf("%d %d\n", width, height);
		printf("%d\n", max);
		
		// Παρόμοια προσέγγιση με πριν. Ουσιαστικά με την getchar() διαβάζουμε ένα-ένα τα byte και μετά ελέγχουμε εάν αυτά είναι είτε μεγαλύτερα του max ή είναι EOF. Τέλος τα εκτυπώνουμε αν περάσου αυτούς τους ελέγχους.
		for(int i = 1 ; i <= height*width ; i++) {
			if(ch == EOF || ch > max) {
				fprintf(stderr, "Input error!\n");
				exit(1);
			}
			putchar(ch);
			ch = getchar();
		}

		// Όπως και πριν, αν μετά το τελευταίο byte η getchar() διαβάσει και άλλους χαρακτήρες. τότε το πρόγραμμα έχει παραπάνω δεδομένα απο το width*height και τερματίζει με κωδιικό 1.
		if(ch != EOF) { 
			fprintf(stderr, "Input error!\n");
			exit(1);
		}
	}
}











// Η συνάρτηση αφορά τα ορίσματα --to pgm και --threshold. Είναι η μοναδική που παίρνει ως όρισμα μια μεταβλητή. Η τιμή του ορίσματος εξαρτάται από το αν ο χρήστης δώσει ή δεν δώσει threshold.
void convert_ppm_pgm_to_pbm(int T) {  
	// Ίδια ακριβώς προσέγγιση με τις προηγούμενες συναρτήσεις απο τον μαγικό αριθμό μέχρι και τον γνωστό βρόχο μετά το height.
	int ch;
	ch = getchar();
	if(ch != 'P') {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	ch = getchar();
	if(ch != '5' && ch != '2' && ch != '6' && ch != '3' && ch != '4' && ch != '1') {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	int magic_digit = ch;



	while(1) {
        ch = getchar();
        if(ch == '#') {
            while((ch = getchar()) != EOF && ch != '\n') continue;
        }
        else if(ch == '\r' || ch == '\t' || ch == ' ' || ch == '\n') continue;
        else break;
    }


	int count = 0;	
	int width = 0;
	while(ch >='0' && ch <= '9') {
		width = width*10 + (ch - '0');
		count++;
		ch = getchar();
	}
	if(count == 0) {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	count = 0;


	while(1) {
	    if(ch == '#') {
            while((ch = getchar()) != EOF && ch != '\n') continue;
        }
        else if(ch == '\r' || ch == '\t' || ch == ' ' || ch == '\n') ch = getchar();
        else break;    
	}






	int height = 0;
    while(ch >= '0' && ch <= '9') {
        height = height*10 + (ch - '0');
		count++;
        ch = getchar();
    }
	if(count == 0) {
		fprintf(stderr, "Input error!\n");
		exit(1);
	}
	count = 0;


	while(1) {
        if(ch == '#') {
            while((ch = getchar()) != EOF && ch != '\n') continue;
        }
        else if(ch == '\r' || ch == '\t' || ch == ' ' || ch == '\n') ch = getchar();
        else break;
    }







	int pixel = 0;
	int byte = 0;

	// Περίπτωση όπου ο χρήστης εισαγάγει εικόνα binary ppm.
	if(magic_digit == '5') {

		/*Θα δούμε ότι σε αυτήν την περίπτση, όπως και στην περίπτωση ppm ascii, binary και ascii pgm χρειαζόμαστε να διαβάσουμε και τον αριθμο max, προκειμένου να μπορέσουμε να κάνουμε σωστά
		τη μετατροπή σε pbm ανάλογα με το threshold. Στις περιπτώσεις copy pbm binary ή acii, δεν υπάρχει αυτός ο αριθμος. */

		int max = 0;
		while(ch >= '0' && ch <= '9') {
			max= max*10 + (ch - '0');
			count++;
			ch = getchar();
		}
		if (count == 0 ) {
			fprintf(stderr, "Input error!\n");
			exit(1);
		}
		count = 0;


		// Όπως αναφέραμε και πιο πριν με τους λευκούς χαρακτήρες που ακολουθούν μετά τον max.
		if(ch != '\r' && ch != '\t' && ch != ' ' && ch != '\n') {
			fprintf(stderr, "Input error!\n");
			exit(1);
		}


		int Threshold;
		if(T == EOF) {
			Threshold = thresholdT(max);
		}
		else {
			Threshold = T;
			
			// Πρέπει το threshold να είναι μεταξύ του 0 και του max. Για τιμές threshold που δίνει ο χρήστης που ξεπερνάνε το max, το πρόγραμμα πρέπει να τερματίζει με τιμή εξόδου 1. 
			if(Threshold > max ) {
				fprintf(stderr, "Input error!\n");				
				exit(1);
			}
		}




		printf("P4\n");
		printf("%d %d\n", width, height); 
		
		/*Nested loop ισοδύναμο με το να γράψουμε σε ένα loop width*height. Θα δόυμε ότι σε αυτήν την περίπτώση μας βολεύει περισσότερο το nested loop. Πράγματι, για binary κωδικοποίηση pbm, διαβάζουμε με την 
		getchar() ένα byte τη φορά. Ξέρουμε ότι σε ένα byte υπάρχουν 8 εικονοστοιχεία στην ασπρόμαυρη εικόνα. Έτσι, για κάθε επανάληωη του βρόχου, η μεταβλητή byte κάνει left shift κατά 1 bit και μετά με το bitwise OR pixel μπαίνει στη μεταβλητή byte το νέο pixel (δηλαδή byte  = (byte << 1) | pixel)*/
		for(int i = 1 ; i <= height ; i++) { 
			for(int j = 1 ; j <= width ; j++) {
				ch = getchar();
				if(ch == EOF || ch > max) {
						fprintf(stderr, "Input error!\n");
						exit(1);
				}
				
				// Η τιμή που παίρνει (άρα και το χρώμα) η μεταβλητή pixel ανάλογα με το gray pixel της εικόνας και την τιμή του threshold.  
				if(ch <= Threshold) pixel = 1;
				else pixel = 0;
				
				byte = (byte << 1) | pixel; 
				count++; // Κρατάμε και ένα counter σε περίπτωση που το πλάτος δεν είναι πολλαπλάσιο του 8, όπως αναφέρει και η εκφώνηση.
				if(count == 8) { 
					putchar(byte);
					byte = 0;
					count = 0;
				}	
			}
			if(count > 0) { // Αν δεν είναι πολλαπλάσιο του 8, τότε πρέπει αυτά τα (8 - count) bytes να μπουν στην μεταβλητή με όνομα "byte" και να εκτυπωθούν μέσω της putchar().
				byte = (byte << (8 - count));
				putchar(byte);
				byte = 0;
				count = 0;
			} // Ετσι, κάθε φορά που τελειώνει ο δεύτερος βρόχος, κάνουμε έλεγχο για το αν το width είναι πολλαπλάσιο του 8 ή όχι.
		}
	}

	// Περίπτωση ppm binary εικόνα 
	else if(magic_digit == '6') {
		
		// Ίδια ακριβώς προσέγγιση όπως με πριν.
		int max = 0;
		while(ch >= '0' && ch <= '9') {
			max= max*10 + (ch - '0');
			count++;
			ch = getchar();
		}
		if (count == 0 ) {
			fprintf(stderr, "Input error!\n");
			exit(1);
		}
		count = 0;



		if(ch != '\r' && ch != '\t' && ch != ' ' && ch != '\n') {
			fprintf(stderr, "Input error!\n");
			exit(1);
		}


		int Threshold;
		if(T == EOF) {
			Threshold = thresholdT(max);
		}
		else {
			Threshold = T;
			if(Threshold > max ) {
				fprintf(stderr, "Input error!\n");				
				exit(1);
			}
		}






		printf("P4\n");
		printf("%d %d\n", width, height);
		int gray_colors;
		
		// Όπως αναφέραμε, μας βολεύει να κάνουμε nested loop 
		for(int i = 1 ; i <= height ; i++) {
			for(int j = 1 ; j <= width ; j++) {
				
				// Ίδια προσέγγιση όπως και με το ppm binary copy και το ppm to pgm. 
				int R = getchar();
				int G = getchar();
				int B = getchar();
				if(R == EOF || G == EOF || B == EOF || R > max || G > max || B > max ) {
					fprintf(stderr, "Input error!\n");
					exit(1);
				}
				else gray_colors = rgb_formula(R, G, B);
				if(gray_colors <= Threshold) pixel = 1;
				else pixel = 0;
				
				// Ξανά η ίδια προσέγγιση με το left shift και το bitwise OR όπως και πριν.
				byte = (byte << 1) | pixel;
				count++;
				if(count == 8) {
					putchar(byte);
					byte = 0;
					count = 0;
				}
			}
			if(count > 0) {
				byte = (byte << (count - 8));
				putchar(byte);
				byte = 0;
				count = 0;
			}
		}
	}

	// Περίπτωση pgm ascii.
	else if(magic_digit == '2') {
		int max = 0;
		while(ch >= '0' && ch <= '9') {
			max= max*10 + (ch - '0');
			count++;
			ch = getchar();
		}
		if (count == 0 ) {
			fprintf(stderr, "Input error!\n");
			exit(1);
		}
		count = 0;



		if(ch != '\r' && ch != '\t' && ch != ' ' && ch != '\n') {
			fprintf(stderr, "Input error!\n");
			exit(1);
		}


		int Threshold;
		if(T == EOF) {
			Threshold = thresholdT(max);
		}
		else {
			Threshold = T;
			if(Threshold > max ) {
				fprintf(stderr, "Input error!\n");				
				exit(1);
			}
		}






		printf("P1\n");
		printf("%d %d\n", width, height);
		for(int i = 1 ; i <= height ; i++) {
			for(int j = 1 ; j <= width ; j++) {
				while(1) { // Όπως αναφέραμε και πιο πριν, τα εικονοστοιχεία διαχωρίζονται με λευκούς χαρακτήρες.
					if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
					else break;
				}
				int g_color = 0;
				while(ch >= '0' && ch <= '9') { 
					g_color = g_color*10 + (ch -'0');
					count++;
					ch = getchar();
				}
				if(count == 0 || g_color > max) {
					fprintf(stderr, "Input error!\n");
					exit(1);
				}
				count = 0;
				if(g_color <= Threshold) pixel = 1;
				else pixel = 0;
				printf("%d\n", pixel); 
			} 
		}
	}

	// Περίπτωση ppm ascii.
	else if(magic_digit == '3') {
		int max = 0;
		while(ch >= '0' && ch <= '9') {
			max= max*10 + (ch - '0');
			count++;
			ch = getchar();
		}
		if (count == 0 ) {
			fprintf(stderr, "Input error!\n");
			exit(1);
		}
		count = 0;



		if(ch != '\r' && ch != '\t' && ch != ' ' && ch != '\n') {
			fprintf(stderr, "Input error!\n");
			exit(1);
		}



		int Threshold;
		if(T == EOF) {
			Threshold = thresholdT(max);
		}
		else {
			Threshold = T;
			if(Threshold > max ) {
				fprintf(stderr, "Input error!\n");				
				exit(1);
			}
		}





		printf("P1\n");
		printf("%d %d\n", width, height);
		
		// Ίδια προσέγγιση με αυτή των προηγούμεμων συναρτήσεων για ASCII ppm εικόνες.
		for(int i = 1 ; i <= width*height ; i++) {
			int rgb_array[3] = {0};
			for(int j = 1 ; j <= 3 ; j++) {
				while(1) {
					if(ch == '#') {
						while((ch = getchar()) != EOF && ch != '\n') continue;
					}
					else if (ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
					else break;
				}
				int rgb_color = 0;
				while(ch >= '0' && ch <= '9') {
					rgb_color = rgb_color*10 + (ch - '0');
					count++;
					ch = getchar();
				}
				if(count == 0 || rgb_color > max) {
					fprintf(stderr, "Input error!\n");
					exit(1);
				}
				rgb_array[j-1] = rgb_color;
			}

			// Ακριβώς μετά το τέλος του εσωτερικού βρόχου, υπολογίζουνε τις γκρι αποχρώσεις/pixel.
			int gray_colors = rgb_formula(rgb_array[0], rgb_array[1], rgb_array[2]);
			if(gray_colors <= Threshold) pixel = 1;
			else pixel = 0;
			printf("%d\n", pixel);
		}
	}

	// Περίπτωση copy pbm binary.
	else if(magic_digit == '4') {
		if(ch == '\n' || ch == '\r' || ch == '\t' || ch == ' ') { // Όπως και σε προηγούμενες περιπτώσεις, δεν πρέπει το πρώτο byte που διαβαζούμε να είναι λευκος χαρακτήρας. Η τελευταία κλήση της getchar() ήταν στην γνωστή λούπα ακριβώς μετά το height.
			fprintf(stderr, "Input error!\n");
			exit(1);
		}
		printf("P4\n");
		printf("%d %d\n", width, height);
		
		/* Μία γραμμή η οποία ειναι πολλαπλάσιο του 8, περιέχει στην δυαδικη κωδικοποίηση n*byte οπου n % 8 == 0. Αυτό σημαίνει οτι αν έχουμε μια γραμμή που δεν είναι πολλαπλάσιο του 8 τότε,
		 	πρέπει να συμπεριλάβουμε ένα οριακά ολοκληρμένα byte έτσι ώστε να είμαστε σίγουροι ότι δεν θα χαθούν pixels. */
		for(int i = 1 ; i <= ((width + 7) / 8)*height ; i++) {
			if(ch == EOF) { // Δεν πρέπει να διαβάσουμε EOF όσο είμαστε μέσα στο βρόχο για προφανείς λόγους.
				fprintf(stderr, "Input error!\n");
				exit(1);
			}
			putchar(ch);
			ch = getchar();
		}
		if(ch != EOF) { // Ήδη είδαμε οτι αν τα δεδομένα είναι παραπάνω από αυτά που θα έπρεπε, πρέπει να τερματίσει το πρόγραμμα με τιμή εξόδου 1.
			fprintf(stderr, "Input error!\n");
			exit(1);
		}
	}

	// Περίπτωση copy ascii pbm.
	else if(magic_digit == '1') {
		printf("P1\n");
		printf("%d %d\n", width, height);
		
		// Απλά διαβάζουμε τα νούμερα ένα-ένα μέσω της getchar(), τα μετατρέπουμε σε νούμερα και μετά απλά τα εκτυπώμουμε με λευκό χαρακτήρα ενδιάμεσα.
		for(int i = 1 ; i <= width*height ; i++) {
			while(1) {
				if(ch == '\n' || ch == '\t' || ch == ' ' || ch == '\r') ch = getchar();
				else break;
			}
			if((ch - '0') != 0 && (ch - '0') != 1) {
				fprintf(stderr, "Input error!\n");
				exit(1);
			}
			printf("%d\n", (ch - '0'));
			ch = getchar();
		}
	}
}



int main(int argc, char *argv[]) {
	//char *programname = argv[0]; Tο όνμα του προγράμματος πριν την μείσω του argument counter και την αύξηση του argyment vector κατα ένα (1*sizeof(char)) 
	int flag = 0;
	argc--; 
	argv++;
	if(argc == 0) { // Αν ο χρήστης δε δώσει κανένα όρισμα.
		fprintf(stderr, "Usage: ./photoula --to <ppm|pgm|pbm> [options]\n");
		return 1;
	}
	while(argc > 0) { // Περιπτώσεις που ο χρήστης δίνει όρισμα/ορίσματα
		for(int i = 0 ; i < argc ; i++) { // Είναι αναγκαστικό στα ορίσματά μας να υπάρχει το "--to". Για αυτό υλοποιούμε αυτόν τον βρόχο.
			if(strcmp(argv[i], "--to") == 0) {
				flag = 1;
			}
			if(strcmp(argv[i], "--help") == 0) { // Άμα ο χρήστης δώσει όπουδηποτε το όρισμα --help το πρόγραμμα πρέπει να εκτπώνει στο stdout ένα manual και να τερματίζει με κωδικό εξόδου 0.
				printf("Usage: ./photoula --to [ppm|pgm|pbm|] [OPTIONS]\n -[ppm|pgm|pbm] type of conversion available.\n WARNING: pgm|pbm to ppm conversion IS NOT acceptable and given those arguments the program will terminate.\n -[OPTIONS] Available if you want to give your own threshold when converting to pbm images.\n For more information contact the creator of the program in this email address: rafahl.pierropoulos@gmail.com");
				return 0;
			}
		}
		if (flag == 0) { // Όπως είπαμε, αν ο χρήστης δε δώσει όρισμα --to το πρόγραμμα τερματίζει.
			fprintf(stderr,"Usage: ./photoula --to <ppm|pgm|pbm> [options]\n");
			return 1;
		}
		/* Ακολουθεί έλεγχος για τα ορίσματα που δίνει ο χρήστης. Συχνή είναι η χρήση της συνάρτησης strcmp(). 
		Εκμεταλλευόμαστε το γεγονός ότι η τιμή που επιστρέφει ότσν τα string ταυτίζονται, είναι 0- */ 
		if(strcmp(*argv, "--to") == 0) {
			argc--; // Τώρα το argv[0] μεταφέρεται στο επόμενο όρισμα δεξιά.
			argv++;
			if(argc == 0) { // Αν απλά ο χρήστης πληκτρολόγησε --to πάλι το πρόγραμμα πρέπει να τερματίζει.
				fprintf(stderr, "Usage: ./photoula --to <ppm|pgm|pbm> [options]\n");
				return 1;
			}
			if(strcmp(*argv, "ppm") == 0) {
				ppm();
			}
			else if(strcmp(*argv, "pgm") == 0) {
				if(argc > 2 && (strcmp(argv[1], "--to") == 0) && (strcmp(argv[2], "pgm") == 0)) { // Αν ο χρήστης δώσει δύο φορές το ίδιο ζευγάρι ορισμάτων (./photoula --to pgm --to pgm) τότε πάλι το πρόγραμμα τερματίζει.
						fprintf(stderr, "Usage: ./photoula --to <ppm|pgm|pbm> [options]\n");
						return 1;
				}
				if(argc > 1) { // Αν ο χρήστης δώσει άγνωστα στο πρόγραμμα ορίσματα τότε πρέπει να τερματίσει
					fprintf(stderr, "Usage: ./photoula --to <ppm|pgm|pbm> [options]\n");
					return 1;
				}
				convert_ppm_to_pgm();
			}
			else if(strcmp(*argv, "pbm") == 0) {
				char *ptr;
				if((argc > 2) && (strcmp(argv[1], "--threshold") == 0)) {
					int user_input = strtol(argv[2], &ptr, 10); // Με την strtol διαπιστώνουμε πότε ο χρήστης έβαλε για όρισμα δίπλα απο το threshold θετικό αριθμό, αρνητικό αριθμό και μη ακέραια τιμή.
					if(argc > 3 && strcmp(argv[3] ,"--threshold") == 0) { // Ξανά, περίπτωση που ο χρήστης δίνει το ίδιο ζευγάρι ορισμάτων δύο φορές (./photoula --to threshold --to threshold).
						fprintf(stderr, "Usage: ./photoula --to <ppm|pgm|pbm> [options]\n");
						return 1;
					}
					if(user_input < 0) { // Περίπτωση αρνητικού αριθμού
						fprintf(stderr, "Usage: ./photoula --to <ppm|pgm|pbm> [options]\n");
						return 1;
					}
					if(*ptr != '\0') { // Άμα ο χρήστης έγραψε για όρισμα π.χ. 123abc τότε το πρόγραμμα τερματίζει.
						fprintf(stderr, "Usage: ./photoula --to <ppm|pgm|pbm> [options]\n");
						return 1;
					}
					if(user_input >= 0) { // Αν όλα πάνε καλά τότε η τιμή του ορίσματος της συνάρτησης convert_pgm_to_pbm έιναι εκείνη που πληκτρολόγησε ο χρήστης.
						convert_ppm_pgm_to_pbm(user_input);
						return 0;
					}
				}
				else if((argc == 2) && (strcmp(argv[1], "--threshold") == 0)) { // Αν ο χρήστης γράψει --threshold και δε δώσει τιμή, το πρόγραμμα τερματίζει.
					fprintf(stderr, "Usage: ./photoula --to <ppm|pgm|pbm> [options]\n");
					return 1;
				}
				else { // Αλλιώς αν δε δώσει threshold, όπως γράψαμε και στη συνάρτηση, το όρισμα Τ θα γίνει ίσο με την τιμή επιστροφής της συνάρτησης thresholdT
					convert_ppm_pgm_to_pbm(EOF);
					return 0;
				}
			}
			else { // Για ότιδήποτε άλλα ορίσματα πέρα απο τα γνωστά το πρόγραμμα τερματίζει.
				fprintf(stderr, "Usage: ./photoula --to <ppm|pgm|pbm> [options]\n");
				return 1;
			}
		}
		argc--;
		argv++;
	}
	return 0;
}