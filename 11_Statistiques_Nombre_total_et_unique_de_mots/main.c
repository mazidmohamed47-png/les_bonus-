#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOTS 100
#define TAILLE_MOT 50

void compterMots(char *texte) {
    char copie[300];
    strcpy(copie, texte);

    char mots[MAX_MOTS][TAILLE_MOT];
    int nbMotsTotal = 0;
    int nbMotsUniques = 0;

    char *token = strtok(copie, " ");
    while (token != NULL) {
        for (int i = 0; token[i]; i++)
            token[i] = tolower((unsigned char)token[i]);

        nbMotsTotal++;

        int trouve = 0;
        for (int i = 0; i < nbMotsUniques; i++) {
            if (strcmp(mots[i], token) == 0) {
                trouve = 1;
                break;
            }
        }
        if (!trouve) {
            strcpy(mots[nbMotsUniques], token);
            nbMotsUniques++;
        }
        token = strtok(NULL, " ");
    }

    printf("Total de mots : %d\n", nbMotsTotal);
    printf("Mots uniques : %d\n", nbMotsUniques);
}

int main() {
    char texte[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    compterMots(texte);

    return 0;
}

