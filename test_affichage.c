#include <time.h>
#include "../affichage.h"
#include "../console.h"

/**
Fonction   : creerPartieTest
Auteur     : Etudiant BUT1
Param      : p (structure Partie a remplir avec un exemple fixe)
Traitement : Place des tuiles et un serpent connu sur une grille 5x5
Retour     : Aucun
*/
static void creerPartieTest(Partie *p)
{
    int lig, col;

    for (lig = 0; lig < TAILLE_MAX; lig++) {
        for (col = 0; col < TAILLE_MAX; col++) p->grille[lig][col] = 0;
    }
    p->taille = 5;
    p->score = 10;
    p->valeurMax = 4;
    p->etat = ETAT_EN_COURS;
    p->secondesCumulees = 0;
    p->startTime = time(NULL);
    p->serpent.longueur = 3;
    p->serpent.direction = DIR_DROITE;
    p->serpent.corps[0].ligne = 2;
    p->serpent.corps[0].colonne = 2;
    p->serpent.corps[0].valeur = 4;
    p->serpent.corps[1].ligne = 2;
    p->serpent.corps[1].colonne = 1;
    p->serpent.corps[1].valeur = 2;
    p->serpent.corps[2].ligne = 1;
    p->serpent.corps[2].colonne = 1;
    p->serpent.corps[2].valeur = 2;
    p->grille[0][0] = 2;
    p->grille[0][4] = 4;
    p->grille[1][4] = 8;
    p->grille[3][0] = 16;
    p->grille[4][4] = 512;
}

/**
Fonction   : main
Auteur     : Etudiant BUT1
Param      : Aucun
Traitement : Affiche une partie de test pour verifier le plateau et le serpent
Retour     : 0 apres la fermeture du test
*/
int main(void)
{
    Partie partie = {0};

    creerPartieTest(&partie);
    afficherPartie(&partie, "Plateau fixe : la tete est <4> et les segments du corps sont [2].");
    attendreTouche();
    return 0;
}
