#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOTS 100
#define TAILLE_MOT 50

typedef struct {
    char mot[TAILLE_MOT];
    int longueur;
} Mot;

int extraireMotsAvecLongueur(char *texte, Mot mots[]) {
    int nbMots = 0;
    char copie[300];
    strcpy(copie, texte);

    char *token = strtok(copie, " ");
    while (token != NULL) {

        for (int i = 0; token[i]; i++)
            token[i] = tolower((unsigned char)token[i]);

        strcpy(mots[nbMots].mot, token);
        mots[nbMots].longueur = strlen(token);
        nbMots++;

        token = strtok(NULL, " ");
    }
    return nbMots;
}

void triParLongueur(Mot mots[], int nbMots) {
    for (int i = 0; i < nbMots - 1; i++) {
        for (int j = i + 1; j < nbMots; j++) {
            if (mots[i].longueur > mots[j].longueur) {
                Mot temp = mots[i];
                mots[i] = mots[j];
                mots[j] = temp;
            }
        }
    }
}

void afficherTriLongueur(char *texte) {
    Mot mots[MAX_MOTS];
    int nbMots = extraireMotsAvecLongueur(texte, mots);
    triParLongueur(mots, nbMots);

    printf("Mots triés par longueur croissante :\n");
    for (int i = 0; i < nbMots; i++) {
        printf("%s (%d)\n", mots[i].mot, mots[i].longueur);
    }
}

int main() {
     char texte[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    afficherTriLongueur(texte);

    return 0;
}

