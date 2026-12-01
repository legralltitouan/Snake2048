#include <stdlib.h>
#include "serpent.h"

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
