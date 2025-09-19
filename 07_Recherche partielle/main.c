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

void recherchePartielleTriee(char *texte, char *cherche) {
    Mot mots[MAX_MOTS];
    int nbMots = analyserTexte(texte, mots);

    for (int i = 0; cherche[i]; i++)
        cherche[i] = tolower((unsigned char)cherche[i]);

    Mot resultats[MAX_MOTS];
    int nbResultats = 0;

    for (int i = 0; i < nbMots; i++) {
        if (strstr(mots[i].mot, cherche) != NULL) {
            resultats[nbResultats++] = mots[i];
        }
    }

    for (int i = 0; i < nbResultats - 1; i++) {
        for (int j = i + 1; j < nbResultats; j++) {
            if (resultats[i].count < resultats[j].count) {
                Mot temp = resultats[i];
                resultats[i] = resultats[j];
                resultats[j] = temp;
            }
        }
    }

    if (nbResultats == 0) {
        printf("Aucun mot trouvé contenant '%s'.\n", cherche);
        return;
    }

    printf("Mots contenant '%s' (triés par occurrences) :\n", cherche);
    for (int i = 0; i < nbResultats; i++) {
        printf("%s -> longueur:%d, occurrences:%d, positions:[",
               resultats[i].mot, resultats[i].longueur, resultats[i].count);
        for (int j = 0; j < resultats[i].count; j++) {
            printf("%d", resultats[i].positions[j]+1);
            if (j < resultats[i].count - 1) printf(",");
        }
        printf("]\n");
    }
}

int main() {
    char texte[100];
   char  Recherche[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    printf("Veuillez entrer le mot à rechercher : ");
    fgets(Recherche, sizeof(Recherche), stdin);
    Recherche[strcspn(Recherche, "\n")] = '\0';


    recherchePartielleTriee(texte, Recherche);

    return 0;
}
