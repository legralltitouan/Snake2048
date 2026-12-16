#include "jeu.h"

/*
Verifie si le joueur a gagne : un segment du serpent a atteint
OBJECTIF_VICTOIRE (2048)
Retourne 1 si la partie est gagnee, 0 sinon
*/
int verifierVictoire(const Partie *p)
{
    int i;

    /* On parcourt tous les segments du serpent, de la tete a la queue */
    for (i = 0; i < p->serpent.longueur; i++) {
        if (p->serpent.corps[i].valeur >= OBJECTIF_VICTOIRE) {
            return 1;
        }
    }
    return 0;
}
