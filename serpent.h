#ifndef SERPENT_H
#define SERPENT_H
#include "structures.h"

void calculerProchainePosition(int lig, int col, int direction, int *nouvLig, int *nouvCol);
int estCollisionBord(int ligne, int colonne, int taille);
int estCollisionCorps(const Serpent *s, int ligne, int colonne, int ignorerQueue);
int estDirectionValide(const Serpent *s, int nouvelleDirection);
void ajouterSegmentSerpent(Serpent *s, int ligne, int colonne, int valeur);
int fusionnerSegmentsConsecutifs(Serpent *s);
void mettreAJourValeurMax(Partie *p);
void initialiserSerpent(Serpent *s, int taille);
int aucunDeplacementPossible(const Partie *p);

#endif
