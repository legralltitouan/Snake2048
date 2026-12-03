#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "structures.h"

#define SAUV_OK        0
#define SAUV_ABSENT    1
#define SAUV_INVALIDE  2
#define SAUV_ERREUR    3

/* Enregistre la partie dans le fichier de sauvegarde */
int sauvegarderPartie(const Partie *p);

/* Charge la partie depuis le fichier de sauvegarde */
int chargerPartie(Partie *p);

/* Indique si le fichier de sauvegarde existe */
int fichierSauvegardeExiste(void);

#endif
