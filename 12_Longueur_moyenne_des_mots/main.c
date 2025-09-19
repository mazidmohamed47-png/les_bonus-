#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOTS 100
#define TAILLE_MOT 50

void longueurMoyenne(char *texte) {
    char copie[300];
    strcpy(copie, texte);

    char mots[MAX_MOTS][TAILLE_MOT];
    int nbMotsUniques = 0;
    int sommeLongueurs = 0;

    char *token = strtok(copie, " ");
    while (token != NULL) {
        for (int i = 0; token[i]; i++)
            token[i] = tolower((unsigned char)token[i]);

        int trouve = 0;
        for (int i = 0; i < nbMotsUniques; i++) {
            if (strcmp(mots[i], token) == 0) {
                trouve = 1;
                break;
            }
        }
        if (!trouve) {
            strcpy(mots[nbMotsUniques], token);
            sommeLongueurs += strlen(token);
            nbMotsUniques++;
        }

        token = strtok(NULL, " ");
    }

    if (nbMotsUniques > 0) {
        double moyenne = (double)sommeLongueurs / nbMotsUniques;
        printf("Longueur moyenne des mots uniques : %.2f\n", moyenne);
    } else {
        printf("Aucun mot unique trouvé.\n");
    }
}

int main() {
    char texte[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    longueurMoyenne(texte);

    return 0;
}
