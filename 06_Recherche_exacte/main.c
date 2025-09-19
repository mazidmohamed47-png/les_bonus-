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
    int positions[MAX_OCC];
} Mot;

int analyserTexte(char *texte, Mot mots[]) {
    int nbMots = 0;
    int indexMot = 0;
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
                mots[i].positions[mots[i].count - 1] = indexMot;
                trouve = 1;
                break;
            }
        }

        if (!trouve) {
            strcpy(mots[nbMots].mot, token);
            mots[nbMots].longueur = strlen(token);
            mots[nbMots].count = 1;
            mots[nbMots].positions[0] = indexMot;
            nbMots++;
        }

        indexMot++;
        token = strtok(NULL, " ");
    }

    return nbMots;
}

void rechercheExacte(char *texte, char *cherche) {
    Mot mots[MAX_MOTS];
    int nbMots = analyserTexte(texte, mots);

    for (int i = 0; cherche[i]; i++)
        cherche[i] = tolower((unsigned char)cherche[i]);

    int trouve = 0;
    for (int i = 0; i < nbMots; i++) {
        if (strcmp(mots[i].mot, cherche) == 0) {
            printf("%s -> longueur:%d, occurrences:%d, positions:[",
                   mots[i].mot, mots[i].longueur, mots[i].count);
            for (int j = 0; j < mots[i].count; j++) {
                printf("%d", mots[i].positions[j]+1);
                if (j < mots[i].count - 1) printf(",");
            }
            printf("]\n");
            trouve = 1;
            break;
        }
    }

    if (!trouve) {
        printf("Le mot '%s' n'a pas été trouvé.\n", cherche);
    }
}

int main() {
   char texte[100];
   char  motRecherche[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    printf("Veuillez entrer le mot à rechercher : ");
    fgets(motRecherche, sizeof(motRecherche), stdin);
    motRecherche[strcspn(motRecherche, "\n")] = '\0';


    rechercheExacte(texte, motRecherche);

    return 0;
}
