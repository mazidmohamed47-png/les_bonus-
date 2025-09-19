#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compterMots(char *str) {
    int count = 0;
    char *mot = strtok(str, " ");
    while (mot != NULL) {
        count++;
        mot = strtok(NULL, " ");
    }

    return count;
}




int main()
{

    char texte[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    printf("Texte : %s\n", texte);

    char copie[100];
    strcpy(copie, texte);

    int nbMots = compterMots(copie);
    printf("Nombre de mots : %d\n", nbMots);

    return 0;
}
