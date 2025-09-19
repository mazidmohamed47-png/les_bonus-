#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void supprimerPonctuation(char *str) {
    int i = 0, j = 0;
    while (str[i] != '\0') {

        if (str[i] != '.' && str[i] != ',' && str[i] != '!' &&
            str[i] != '?' && str[i] != ';' && str[i] != ':') {
            str[j] = str[i];
            j++;
        }else {

            if (j > 0 && str[j - 1] != ' ') {
                str[j] = ' ';
                j++;
            }
        }
        i++;
    }
    str[j] = '\0';
}

int main()
{
   char texte[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    printf("Texte original : %s\n", texte);

    supprimerPonctuation(texte);

    printf("Texte sans ponctuation : %s\n", texte);

    return 0;
}
