#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOTS 100
#define TAILLE_MOT 50

typedef struct {
    char mot[TAILLE_MOT];
    int count;
} Mot;

void compterOccurrences(char *texte) {
    Mot mots[MAX_MOTS];
    int nbMots = 0;
    char copie[200];

    strcpy(copie, texte);

    char *token = strtok(copie, " ");
    while (token != NULL) {

        for (int i = 0; token[i]; i++) {
            token[i] = tolower((unsigned char)token[i]);
        }
        int trouve = 0;
        for (int i = 0; i < nbMots; i++) {
            if (strcmp(mots[i].mot, token) == 0) {
                mots[i].count++;
                trouve = 1;
                break;
            }
        }

        if (!trouve) {
            strcpy(mots[nbMots].mot, token);
            mots[nbMots].count = 1;
            nbMots++;
        }

        token = strtok(NULL, " ");
    }
    for (int i = 0; i < nbMots; i++) {
        printf("%s: %d\n", mots[i].mot, mots[i].count);
    }
}

int main() {
     char texte[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    compterOccurrences(texte);

    return 0;
}

