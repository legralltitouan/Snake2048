#include <stdio.h>
#include <stdlib.h>
#include "affichage.h"
#include "grille.h"

static void afficherLigneSeparation(int taille)
{
    for (int j = 0; j < taille; j++)
    {
        printf("+------");
    }
    printf("+\n");
}

void afficherSerpent(const Partie *p,int i,int j)
{
    int ids = indiceSegmentSurCase(&p->serpent, i, j);
    printf(" %4d |", &p->serpent.corps[ids].valeur);
    if (ids==0)
    {
        printf(" <=> |");
    }
    else if (ids>=0)
    {
        printf("[%4d]|", p->serpent.corps[ids].valeur);
    }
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
            if (p->grille[i][j] == 0 && indiceSegmentSurCase(&p->serpent,i,j)==-1)
            {
                printf("      |");
            }
            else if (p->grille[i][j] == 0)
            {
                afficherSerpent(p,i,j);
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
