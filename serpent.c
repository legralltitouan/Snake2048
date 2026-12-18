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

    if (nouvelleDirection < DIR_HAUT || nouvelleDirection > DIR_DROITE) {
        return 0;
    }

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


/* Ajoute un segment a la fin du serpent. */
void ajouterSegmentSerpent(Serpent *s, int ligne, int colonne, int valeur)
{
    if (s->longueur >= MAX_SEGMENTS) return;
    s->corps[s->longueur].ligne = ligne;
    s->corps[s->longueur].colonne = colonne;
    s->corps[s->longueur].valeur = valeur;
    s->longueur++;
}

/* Fusionne les valeurs egales a la queue et retourne les points gagnes. */
int fusionnerSegmentsConsecutifs(Serpent *s)
{
    int points = 0;
    int queue;

    while (s->longueur >= 2) {
        queue = s->longueur - 1;
        if (s->corps[queue].valeur != s->corps[queue - 1].valeur) break;
        s->corps[queue - 1].valeur *= 2;
        points += s->corps[queue - 1].valeur;
        s->longueur--;
    }
    return points;
}

/* Met a jour la plus grande valeur presente dans le serpent. */
void mettreAJourValeurMax(Partie *p)
{
    int i;
    for (i = 0; i < p->serpent.longueur; i++) {
        if (p->serpent.corps[i].valeur > p->valeurMax) {
            p->valeurMax = p->serpent.corps[i].valeur;
        }
    }
}

/* Place la tete au milieu de la grille et demarre vers la droite. */
void initialiserSerpent(Serpent *s, int taille)
{
    s->corps[0].ligne = taille / 2;
    s->corps[0].colonne = taille / 2;
    s->corps[0].valeur = 2;
    s->longueur = 1;
    s->direction = DIR_DROITE;
}

/* Verifie si une direction libre reste autour de la tete. */
int aucunDeplacementPossible(const Partie *p)
{
    int direction, ligne, colonne, ignorerQueue;

    for (direction = DIR_HAUT; direction <= DIR_DROITE; direction++) {
        if (!estDirectionValide(&p->serpent, direction)) continue;
        calculerProchainePosition(p->serpent.corps[0].ligne,
                                  p->serpent.corps[0].colonne,
                                  direction, &ligne, &colonne);
        if (estCollisionBord(ligne, colonne, p->taille)) continue;
        ignorerQueue = p->grille[ligne][colonne] == 0;
        if (!estCollisionCorps(&p->serpent, ligne, colonne, ignorerQueue)) return 0;
    }
    return 1;
}
