#include <stdio.h>
#include <stdlib.h>
#include "affichage.h"

static void afficherLigneSeparation(int taille)
{
    for (int j = 0; j < taille; j++)
    {
        printf("+------");
    }
    printf("+\n");
}

void afficherGrille(int taille, const Partie *p)
{
    system("cls");
    printf("=== SNAKE 2048 ===\n\n");

    if (p == NULL || taille <= 0 || taille > TAILLE_MAX)
    {
        return;
    }

    afficherLigneSeparation(taille);

    for (int i = 0; i < taille; i++)
    {
        printf("|");
        for (int j = 0; j < taille; j++)
        {
            if (p->grille[i][j] == 0)
            {
                printf("      |");
            }
            else
            {
                printf(" %4d |", p->grille[i][j]);
            }
        }
        printf("\n");
        afficherLigneSeparation(taille);
    }

    printf("\nScore : %d | Max : %d\n", p->score, p->valeurMax);

}
