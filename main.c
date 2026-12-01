#include <stdio.h>
#include <conio.h>
#include "menu.h"

int main(void)
{
    int choix;
    do
    {
        choix = menuPrincipal();

    if (choix == 0)
    {
        printf("\nLancement du jeu... (a brancher)\n");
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
