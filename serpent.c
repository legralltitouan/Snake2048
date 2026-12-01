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
