#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOTS 100
#define TAILLE_MOT 50
#define MAX_OCC 50

typedef struct {
    char mot[TAILLE_MOT];
    int longueur;
    int count;
} Mot;

void analyserTexte(char *texte) {
    Mot mots[MAX_MOTS];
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
                mots[i].count++;
                trouve = 1;
                break;
            }
        }

        if (!trouve) {
            strcpy(mots[nbMots].mot, token);
            mots[nbMots].longueur = strlen(token);
            mots[nbMots].count = 1;
            nbMots++;
        }

        token = strtok(NULL, " ");
    }

    Mot *plusLong = &mots[0];
    Mot *plusCourt = &mots[0];
    Mot *plusFrequent = &mots[0];

    for (int i = 1; i < nbMots; i++) {
        if (mots[i].longueur > plusLong->longueur) plusLong = &mots[i];
        if (mots[i].longueur < plusCourt->longueur) plusCourt = &mots[i];
        if (mots[i].count > plusFrequent->count) plusFrequent = &mots[i];
    }

    printf("Plus long : %s (%d)\n", plusLong->mot, plusLong->longueur);
    printf("Plus court : %s (%d)\n", plusCourt->mot, plusCourt->longueur);
    printf("Plus fréquent : %s (%d)\n", plusFrequent->mot, plusFrequent->count);
}

int main() {
    char texte[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    analyserTexte(texte);

    return 0;
}
