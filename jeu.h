#ifndef JEU_H
#define JEU_H

#include "structures.h"

void initialiserNouvellePartie(Partie *p, int taille);
int verifierVictoire(const Partie *p);
void deplacerSerpentUnPas(Partie *p);
void jouerPartie(Partie *p);

#endif
