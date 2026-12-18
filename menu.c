#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "menu.h"
#include "structures.h"
#include "console.h"

int menuPrincipal(void)
{
    int selection=0;
    int touche;
    while(1)
    {
        affichermenu(selection);
        touche = _getch();
        if(touche== TOUCHE_SPECIALE)
        {
            touche=_getch();

            if(touche==TOUCHE_FLECHE_HAUT)
            {
                selection=(selection+NB_BOUTONS -1) % NB_BOUTONS;
            }
            else if (touche==TOUCHE_FLECHE_BAS)
            {
                selection = (selection + 1) % NB_BOUTONS;
            }
        }
        else if(touche==TOUCHE_ENTRER)
        {
            return selection;
        }
    }
}


void affichermenu(int selection)
    {
        const char *bouton[NB_BOUTONS]={
        "Jouer",
        "Charger une partie",
        "Regles",
        "Quitter"
    };
    int i;
    effacerConsole();
    printf("=====================\n");
    printf("    SNAKE 2048\n");
    printf("=====================\n\n");

    for (i = 0; i < NB_BOUTONS; i++)
    {
        if (i == selection)
            printf("  >> %s <<\n", bouton[i]);
        else
            printf("     %s\n", bouton[i]);
    }
    printf("\nFleches haut/bas : naviguer | Entree : valider\n");
    }




void afficherRegles(void)
{
    effacerConsole();
    printf("=== REGLES ===\n\n");
    printf("-Le serpent ne doit pas sortir de la grille\n-Le serpent ne doit pas repasser sur son corp\n");
    printf("\nAppuie sur une touche pour revenir au menu...");
    _getch();
}
