#ifndef MENU_H
#define MENU_H

#define NB_BOUTONS 4

typedef enum
{
    choix_jouer,
    choix_charger,
    choix_regles,
    choix_quitter
} ChoixMenu ;

void affichermenu(int selection);
void afficherRegles(void);
int menuPrincipal(void);
void afficherGrille(int);
#endif
