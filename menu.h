#ifndef MENU_H
#define MENU_H

#define NB_BOUTONS 4

typedef enum
{

    choix_quitter,
} ChoixMenu ;

void affichermenu(int selection);
void afficherRegles(void);
int menuPrincipal(void);

#endif
