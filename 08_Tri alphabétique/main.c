#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOTS 100
#define TAILLE_MOT 50

typedef struct {
    char mot[TAILLE_MOT];
} Mot;

int extraireMots(char *texte, Mot mots[]) {
    int nbMots = 0;
    char copie[300];
    strcpy(copie, texte);

    char *token = strtok(copie, " ");
    while (token != NULL) {
        for (int i = 0; token[i]; i++)
            token[i] = tolower((unsigned char)token[i]);
        int trouve = 0;
        for (int i = 0; i < nbMots; i++) {
            if (strcmp(mots[i].mot, token) == 0) {
                trouve = 1;
                break;
            }
        }

        if (!trouve) {
            strcpy(mots[nbMots].mot, token);
            nbMots++;
        }
        token = strtok(NULL, " ");
    }
    return nbMots;
}

void triAlphabetique(Mot mots[], int nbMots) {
    for (int i = 0; i < nbMots - 1; i++) {
        for (int j = i + 1; j < nbMots; j++) {
            if (strcmp(mots[i].mot, mots[j].mot) > 0) {
                Mot temp = mots[i];
                mots[i] = mots[j];
                mots[j] = temp;
            }
        }
    }
}

void afficherMotsTries(char *texte) {
    Mot mots[MAX_MOTS];
    int nbMots = extraireMots(texte, mots);
    triAlphabetique(mots, nbMots);

    printf("Mots triés alphabétiquement :\n");
    for (int i = 0; i < nbMots; i++) {
        printf("%s\n", mots[i].mot);
    }
}

int main() {
    char texte[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    printf("Texte : %s\n\n", texte);
    afficherMotsTries(texte);

    return 0;
}
