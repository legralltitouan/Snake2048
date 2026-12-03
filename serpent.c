#include <stdlib.h>
#include "serpent.h"
#include "structures.h"

/*
Calcule les coordonnees de la case suivante selon la direction (la touche préssée) donnee
*/
void calculerProchainePosition(int lig, int col, int direction, int *nouvLig, int *nouvCol)
{
    *nouvLig = lig;
    *nouvCol = col;

    if (direction == DIR_HAUT) {
        (*nouvLig)--;
    } else if (direction == DIR_BAS) {
        (*nouvLig)++;
    } else if (direction == DIR_GAUCHE) {
        (*nouvCol)--;
    } else if (direction == DIR_DROITE) {
        (*nouvCol)++;
    }
}

/*
Verifie si les coordonnees sortent des limites de la grille de jeu
*/
int estCollisionBord(int ligne, int colonne, int taille)
{
    if (ligne < 0 || ligne >= taille || colonne < 0 || colonne >= taille) {
        return 1;
    }
    return 0;
}

/*
Verifie si la case (ligne, colonne) percute un segment du serpent
*/
int estCollisionCorps(const Serpent *s, int ligne, int colonne, int ignorerQueue)
{
    int limite = s->longueur;
    int i;

    if (ignorerQueue != 0 && s->longueur > 0) {
        limite = s->longueur - 1;
    }

    for (i = 0; i < limite; i++) {
        if (s->corps[i].ligne == ligne && s->corps[i].colonne == colonne) {
            return 1;
        }
    }
    return 0;
}

/*
Verifie que la nouvelle direction ne fait pas faire demi-tour au serpent
(la tete ne doit pas aller sur la case du cou, corps[1])
Retourne 1 si la direction est autorisee, 0 sinon
*/
int estDirectionValide(const Serpent *s, int nouvelleDirection)
{
    int lig;
    int col;

    /* Un serpent d'un seul segment n'a pas de cou : tout est permis */
    if (s->longueur < 2) {
        return 1;
    }

    /* Case ou irait la tete avec la nouvelle direction (calcul temporaire) */
    calculerProchainePosition(s->corps[0].ligne, s->corps[0].colonne,
                              nouvelleDirection, &lig, &col);

    /* Si c'est la case du cou, c'est un demi-tour */
    if (lig == s->corps[1].ligne && col == s->corps[1].colonne) {
        return 0;
    }
    return 1;
}

/*
Ajoute un segment a la queue du serpent quand il mange une tuile
(ligne, colonne) : position du nouveau segment sur la grille
valeur : valeur de la tuile mangee
Ne fait rien si le serpent a deja MAX_SEGMENTS segments
*/
void ajouterSegmentSerpent(Serpent *s, int ligne, int colonne, int valeur)
{
    /* Le tableau est plein : on ne peut plus ajouter de segment */
    if (s->longueur >= MAX_SEGMENTS) {
        return;
    }

    /* On remplit la premiere case libre, juste apres la queue */
    s->corps[s->longueur].ligne = ligne;
    s->corps[s->longueur].colonne = colonne;
    s->corps[s->longueur].valeur = valeur;

    /* Le serpent a maintenant un segment de plus */
    s->longueur = s->longueur + 1;
}
