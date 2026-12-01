#ifndef MENU_H
#define MENU_H

#define NB_BOUTONS 4

typedef enum
{
<<<<<<< HEAD

    choix_quitter,
} ChoixMenu ;

void affichermenu(int selection);
void afficherRegles(void);
int menuPrincipal(void);
=======
    CHOIX_JOUER,
    CHOIX_CHARGER,
    CHOIX_REGLES,
    CHOIX_QUITTER
} ChoixMenu;

int menuPrincipal(void);
void afficherRegles(void);
>>>>>>> 447338af9ae5350dd351e1911cf8ee923c1cc00b

#endif
