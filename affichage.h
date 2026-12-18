#ifndef AFFICHER_H
#define AFFICHER_H
#include "structures.h"

static void afficherLigneSeparation(int taille);
void afficherGrille(int taille, const Partie *p);
void afficherSerpent(const Partie *p,int i,int j);
void afficherFin(const Partie *p);
#endif
