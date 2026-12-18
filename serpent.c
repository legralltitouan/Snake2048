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

/*
Fusionne les 2 derniers segments du serpent tant qu'ils ont la meme valeur
(fusions en chaine : [4][2][2] -> [4][4] -> [8]).
Le nouveau segment arrive toujours a la queue (ajouterSegmentSerpent),
donc seule la queue peut fusionner avec sa voisine.
Retourne les points gagnes (la somme des valeurs obtenues par fusion)
*/
int fusionnerSegmentsConsecutifs(Serpent *s)
{
    int points = 0;

    /* Tant qu'il y a au moins 2 segments ET que les 2 derniers sont egaux */
    while (s->longueur >= 2
           && s->corps[s->longueur - 1].valeur == s->corps[s->longueur - 2].valeur) {
        /* L'avant-dernier prend la valeur doublee */
        s->corps[s->longueur - 2].valeur = s->corps[s->longueur - 2].valeur * 2;
        points = points + s->corps[s->longueur - 2].valeur;

        /* La queue disparait : le segment fusionne devient la nouvelle queue */
        s->longueur = s->longueur - 1;
    }
    return points;
}

/*
Met a jour p->valeurMax : la plus grande valeur parmi les segments du serpent
(le plus gros bloc que possede le joueur, a ne pas confondre avec le score)
*/
void mettreAJourValeurMax(Partie *p)
{
    int i;
    int max = 0;   /* le record : au depart 0, le premier segment le battra forcement */

    /* On regarde chaque segment, de la tete a la queue */
    for (i = 0; i < p->serpent.longueur; i++) {
        /* Si ce segment bat le record, il devient le nouveau record */
        if (p->serpent.corps[i].valeur > max) {
            max = p->serpent.corps[i].valeur;
        }
    }

    /* On range le record dans la partie */
    p->valeurMax = max;
}

/*
Place le serpent au debut d'une partie : une seule tete de valeur 2
au milieu de la grille, qui part vers la droite
*/
void initialiserSerpent(Serpent *s, int taille)
{
    /* La tete (case 0) au milieu de la grille */
    s->corps[0].ligne = taille / 2;
    s->corps[0].colonne = taille / 2;
    s->corps[0].valeur = 2;

    /* Au depart, le serpent n'a que sa tete : 1 segment */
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
