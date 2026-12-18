#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "menu.h"
#include "jeu.h"
#include "sauvegarde.h"

/* Relie le menu a la creation et au chargement des parties. */
int main(void)
{
    Partie partie;
    int choix, taille, resultat, caractere;

    srand((unsigned int)time(NULL));
    do {
        choix = menuPrincipal();
        if (choix == choix_jouer) {
            printf("Choisissez une taille de grille entre 5 et 10 : ");
            if (scanf("%d", &taille) != 1) taille = TAILLE_DEFAUT;
            while ((caractere = getchar()) != '\n' && caractere != EOF) {
            }
            initialiserNouvellePartie(&partie, taille);
            jouerPartie(&partie);
        } else if (choix == choix_charger) {
            resultat = chargerPartie(&partie);
            if (resultat == SAUV_OK) jouerPartie(&partie);
            else {
                printf("Aucune sauvegarde valide. Appuyez sur une touche.");
                (void)_getch();
            }
        } else if (choix == choix_regles) {
            afficherRegles();
        }
    } while (choix != choix_quitter);

    printf("Au revoir !\n");
    return EXIT_SUCCESS;
}
