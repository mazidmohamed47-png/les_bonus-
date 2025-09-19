#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_MOTS 100
#define TAILLE_MOT 50

void trierLettres(char *mot, char *resultat) {
    strcpy(resultat, mot);
    int len = strlen(resultat);
    for (int i = 0; i < len - 1; i++) {
        for (int j = i + 1; j < len; j++) {
            if (resultat[i] > resultat[j]) {
                char temp = resultat[i];
                resultat[i] = resultat[j];
                resultat[j] = temp;
            }
        }
    }
}

void trouverAnagrammes(char *texte) {
    char copie[300];
    strcpy(copie, texte);

    char *mots[MAX_MOTS];
    int nbMots = 0;

    char *token = strtok(copie, " ");
    while (token != NULL) {

        for (int i = 0; token[i]; i++)
            token[i] = tolower((unsigned char)token[i]);

        mots[nbMots] = strdup(token);
        nbMots++;
        token = strtok(NULL, " ");
    }

    printf("Anagrammes trouvés :\n");

    int trouve = 0;
    for (int i = 0; i < nbMots - 1; i++) {
        char sorted1[TAILLE_MOT];
        trierLettres(mots[i], sorted1);

        for (int j = i + 1; j < nbMots; j++) {
            char sorted2[TAILLE_MOT];
            trierLettres(mots[j], sorted2);

            if (strcmp(sorted1, sorted2) == 0) {
                printf("%s <-> %s\n", mots[i], mots[j]);
                trouve = 1;
            }
        }
    }

    if (!trouve) {
        printf("Aucun anagramme trouvé.\n");
    }

    for (int i = 0; i < nbMots; i++)
        free(mots[i]);
}

int main() {
   char texte[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    trouverAnagrammes(texte);

    return 0;
}
