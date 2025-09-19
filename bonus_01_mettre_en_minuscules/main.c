#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void toLowerCase(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + 32;
        }
        i++;
    }
}

int main()
{
    char texte[100];

    printf("veuillez entrer un texte : "),
    fgets(texte,sizeof(texte),stdin),
    texte[strcspn(texte, "\n")] = '\0';

    printf("Texte original : %s\n", texte);

    toLowerCase(texte);

    printf("Texte en minuscules : %s\n", texte);

    return 0;
}

