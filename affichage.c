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
        printf("<%4d>|", p->serpent.corps[ids].valeur);
    }
    else if (ids>=0)
    {
        printf("[%4d]|", p->serpent.corps[ids].valeur);
    }
}

void afficherFin(const Partie *p)
{
    if(p->etat==ETAT_VICTOIRE)
    {
        printf(" _   _ _____ _____ _____ _____ ___________ _____ \n");
        printf("| | | |_   _/  __ \_   _|  _  |_   _| ___ \  ___|\n");
        printf("| | | | | | | /  \/ | | | | | | | | | |_/ / |__  \n");
        printf("| | | | | | | |     | | | | | | | | |    /|  __| \n");
        printf("\ \_/ /_| |_| \__/\ | | \ \_/ /_| |_| |\ \| |___ \n");
        printf(" \___/ \___/ \____/ \_/  \___/ \___/\_| \_\____/ \n");
        printf("\nScore : %d | Max : %d | Temps(s) : %d\n", p->score, p->valeurMax,p->secondesCumulees);
        printf("Rien ne te resiste !\n");
    }
    if(p->etat==ETAT_DEFAITE_BORD)
    {
        printf("______ ___________ ___  _____ _____ _____ \n");
        printf("|  _  \  ___|  ___/ _ \|_   _|_   _|  ___|\n");
        printf("| | | | |__ | |_ / /_\ \ | |   | | | |__  \n");
        printf("| | | |  __||  _||  _  | | |   | | |  __| \n");
        printf("| |/ /| |___| |  | | | |_| |_  | | | |___\n");
        printf("|___/ \____/\_|  \_| |_/\___/  \_/ \____/ \n");
        printf("\nScore : %d | Max : %d | Temps(s) : %d\n", p->score, p->valeurMax,p->secondesCumulees);
        printf("Tu vas ou comme ca ?")
    }
    if(p->etat==ETAT_DEFAITE_CORPS)
    {
        printf("______ ___________ ___  _____ _____ _____ \n");
        printf("|  _  \  ___|  ___/ _ \|_   _|_   _|  ___|\n");
        printf("| | | | |__ | |_ / /_\ \ | |   | | | |__  \n");
        printf("| | | |  __||  _||  _  | | |   | | |  __| \n");
        printf("| |/ /| |___| |  | | | |_| |_  | | | |___\n");
        printf("|___/ \____/\_|  \_| |_/\___/  \_/ \____/ \n");
        printf("\nScore : %d | Max : %d | Temps(s) : %d\n", p->score, p->valeurMax,p->secondesCumulees);
        printf("Ton corps n'est pas comestible !")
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

    printf("\nScore : %d | Max : %d | Temps(s) : %d\n", p->score, p->valeurMax,p->secondesCumulees);
}
