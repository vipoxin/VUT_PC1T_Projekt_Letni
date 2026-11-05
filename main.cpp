// projekt1.cpp: Definuje vstupní bod pro aplikaci.
//

#include "projekt1.h"

using namespace std;

int main() {
	int znak;
	int hodnota = 0;
	int* i = &hodnota;
	char* pomocny;
	int k = 2;
	char* text = (char*)malloc(1 * sizeof(char));
	printf("dejmi mi neco:");

	while ((znak = getchar()) != '\n' && znak != EOF) {
		if (znak != '\b') {//backspace problem posunem index o jedno zpet. Kdyz je backspace tak neprobehne nova alokace.



			pomocny = (char*)realloc(text, k * sizeof(char));//realloc pridava vzdy jeden bajty mame jiny ukazatel protože by se prepsala prvni byt
			k++;
			if (pomocny == 0) {						//vraci kdyz nebude pridelen blok z pameti
				printf("Moc druhy vstup");
				return 1;
			}
			text = pomocny; //nahrajeme ukazatel z promocny do textu
			text[*i] = znak;
			(*i)++;
		}
		else (*i)--;



	}
	text[*i] = '\0';
	int j = 0;
	for (j;j < *i;j++) {
		printf("%c", text[j]);
		}
	}




 
