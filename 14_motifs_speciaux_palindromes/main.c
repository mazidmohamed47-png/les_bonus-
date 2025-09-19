#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOTS 100
#define TAILLE_MOT 50

int estPalindrome(char *mot) {
    int i = 0, j = strlen(mot) - 1;
    while (i < j) {
        if (mot[i] != mot[j])
            return 0;
        i++;
        j--;
    }
    return 1;
}

void trouverPalindromes(char *texte) {
    char copie[300];
    strcpy(copie, texte);

    char *token = strtok(copie, " ");
    printf("Palindromes trouvés : ");
    int trouve = 0;

    while (token != NULL) {

        for (int i = 0; token[i]; i++)
            token[i] = tolower((unsigned char)token[i]);

        if (estPalindrome(token)) {
            if (trouve) printf(", ");
            printf("%s", token);
            trouve = 1;
        }

        token = strtok(NULL, " ");
    }

    if (!trouve) {
        printf("Aucun palindrome trouvé");
    }

    printf("\n");
}

int main() {
    char texte[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    trouverPalindromes(texte);

    return 0;
}
