#include <stdio.h>
#include <conio.h>
#include "menu.h"
#include "grille.h"
#include "affichage.h"

int main(void)
{
    int choix,taille;
    do
    {
        choix = menuPrincipal();

    if (choix == 0)
    {
        do
        {


        printf("\nChoisissez une taille de grille entre 5,7 et 10\n");
        printf("\nTapez votre choix ici :\n");
        scanf("%i",&taille);
        }
        while(taille!=5&&taille!=7&&taille!=10);
        Partie p = {0};
        p.taille = taille;
        genererTuilesInitiales(&p);
        afficherGrille(taille,&p);
        _getch();

    }
    if (choix == 1)
    {
        printf("\nChargement de la partie... (a brancher)\n");
        _getch();

    }
    if (choix == 2)
    {
        afficherRegles();

    }
    if (choix == 3)
    {
        printf("\nAu revoir !\n");

    }
    }
    while (choix != choix_quitter);


    return 0;
}
