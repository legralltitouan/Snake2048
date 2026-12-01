#include <stdio.h>
#include <conio.h>
#include "menu.h"

int main(void)
{
<<<<<<< HEAD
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

=======
    afficherRegles();
>>>>>>> 447338af9ae5350dd351e1911cf8ee923c1cc00b

    return 0;
}
