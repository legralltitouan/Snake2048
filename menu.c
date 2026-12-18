#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include "menu.h"
#include "grille.h"
#include "affichage.h"
#include "structures.h"
#include "console.h"
#include "jeu.h"
#include "sauvegarde.h"

int menuPrincipal(void)
{
    int selection = choix_jouer;
    int touche;

    while (1) {
        affichermenu(selection);
        touche = _getch();
        if (touche == TOUCHE_SPECIALE || touche == 0) {
            touche = _getch();
            if (touche == TOUCHE_FLECHE_HAUT) {
                selection = (selection + NB_BOUTONS - 1) % NB_BOUTONS;
            } else if (touche == TOUCHE_FLECHE_BAS) {
                selection = (selection + 1) % NB_BOUTONS;
            }
        } else if (touche == TOUCHE_ENTRER || touche == '\n') {
            return selection;
        }
    }
}

void affichermenu(int selection)
{
    const char *bouton[NB_BOUTONS] = {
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
    for (i = 0; i < NB_BOUTONS; i++) {
        if (i == selection) printf("  >> %s <<\n", bouton[i]);
        else printf("     %s\n", bouton[i]);
    }
    printf("\nFleches haut/bas : naviguer | Entree : valider\n");
}

void afficherRegles(void)
{
    effacerConsole();
    printf("=== REGLES ===\n\n");
    printf("- Le serpent ne doit pas sortir de la grille.\n");
    printf("- Le serpent ne doit pas toucher son propre corps.\n");
    printf("- Les fleches servent a le diriger.\n");
    printf("- Manger une tuile fait grandir ou fusionner le serpent.\n");
    printf("- Atteignez 2048 pour gagner.\n\n");
    printf("Appuyez sur une touche pour revenir au menu...");
    (void)_getch();
}

int start(void)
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
