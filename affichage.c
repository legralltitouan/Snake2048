#include <conio.h>
#include <stdio.h>
#include <time.h>
#include "affichage.h"
#include "grille.h"
#include "console.h"

/* Affiche une ligne de separation de la grille. */
static void afficherLigneSeparation(int taille)
{
    int colonne;

    for (colonne = 0; colonne < taille; colonne++) {
        printf("+------");
    }
    printf("+\n");
}

/* Affiche le serpent ou une tuile dans une case. */
static void afficherCase(const Partie *p, int ligne, int colonne)
{
    int segment = indiceSegmentSurCase(&p->serpent, ligne, colonne);

    if (segment == 0) {
        printf("<%4d>", p->serpent.corps[segment].valeur);
    } else if (segment > 0) {
        printf("[%4d]", p->serpent.corps[segment].valeur);
    } else if (p->grille[ligne][colonne] > 0) {
        printf(" %4d ", p->grille[ligne][colonne]);
    } else {
        printf("      ");
    }
}

/* Affiche la grille, le score, la valeur maximale et le temps. */
void afficherGrille(int taille, const Partie *p)
{
    int ligne, colonne, temps;

    effacerConsole();
    printf("=== SNAKE 2048 ===\n\n");
    if (p == NULL || taille < TAILLE_MIN || taille > TAILLE_MAX) return;

    afficherLigneSeparation(taille);
    for (ligne = 0; ligne < taille; ligne++) {
        printf("|");
        for (colonne = 0; colonne < taille; colonne++) {
            afficherCase(p, ligne, colonne);
            printf("|");
        }
        printf("\n");
        afficherLigneSeparation(taille);
    }

    temps = p->secondesCumulees + (int)difftime(time(NULL), p->startTime);
    printf("Score : %d | Max : %d | Temps : %02d:%02d\n",
           p->score, p->valeurMax, temps / 60, temps % 60);
    printf("Fleches : diriger | S : sauvegarder | Q : menu\n");
}

/* Affiche la raison de fin et attend un appui clavier. */
void afficherFinPartie(const Partie *p)
{
    if (p->etat == ETAT_VICTOIRE) printf("Victoire : vous avez obtenu 2048 !\n");
    else if (p->etat == ETAT_DEFAITE_BORD) printf("Defaite : collision avec un bord.\n");
    else if (p->etat == ETAT_DEFAITE_CORPS) printf("Defaite : collision avec le serpent.\n");
    else if (p->etat == ETAT_DEFAITE_BLOQUE) printf("Defaite : aucun mouvement possible.\n");
    printf("Score final : %d | Temps : %d secondes\n", p->score, p->secondesCumulees);
    printf("Appuyez sur une touche pour revenir au menu...");
    (void)_getch();
}
