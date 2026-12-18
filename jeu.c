<<<<<<< HEAD
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "jeu.h"
#include "grille.h"
#include "serpent.h"
#include "affichage.h"
#include "sauvegarde.h"
#include "console.h"

/*
Initialise les informations, la grille, le serpent et les tuiles
*/

void initialiserNouvellePartie(Partie *p, int taille)
{
    if (taille < TAILLE_MIN || taille > TAILLE_MAX) taille = TAILLE_DEFAUT;
    p->taille = taille;
    p->score = 0;
    p->valeurMax = 2;
    p->etat = ETAT_EN_COURS;
    p->secondesCumulees = 0;
    p->startTime = time(NULL);
    viderGrille(p);
    placerSerpent(p);
    genererTuilesInitiales(p);
}

/*
Compare la valeur maximale obtenue avec l'objectif 2048
*/
int verifierVictoire(const Partie *p)
{
    return p->valeurMax >= OBJECTIF_VICTOIRE;
}

/*
Convertit une commande de fleche en direction du serpent
*/
static int commandeEnDirection(int commande)
{
    if (commande == CMD_HAUT) return DIR_HAUT;
    if (commande == CMD_BAS) return DIR_BAS;
    if (commande == CMD_GAUCHE) return DIR_GAUCHE;
    if (commande == CMD_DROITE) return DIR_DROITE;
    return -1;
}

/*
Gere le mouvement, les collisions, la tuile mangee, les fusions et la fin
*/
void deplacerSerpentUnPas(Partie *p)
{
    Serpent *s = &p->serpent;
    int lig, col, ancienneLigne, ancienneColonne, tuile, i;

    calculerProchainePosition(s->corps[0].ligne, s->corps[0].colonne,
                              s->direction, &lig, &col);
    if (estCollisionBord(lig, col, p->taille)) {
        p->etat = ETAT_DEFAITE_BORD;
        return;
    }
    tuile = p->grille[lig][col];
    if (estCollisionCorps(s, lig, col, tuile == 0)) {
        p->etat = ETAT_DEFAITE_CORPS;
        return;
    }

    ancienneLigne = s->corps[s->longueur - 1].ligne;
    ancienneColonne = s->corps[s->longueur - 1].colonne;
    /* Les positions suivent le serpent, mais chaque valeur reste liee a son segment. */
    for (i = s->longueur - 1; i > 0; i--) {
        s->corps[i].ligne = s->corps[i - 1].ligne;
        s->corps[i].colonne = s->corps[i - 1].colonne;
    }
    s->corps[0].ligne = lig;
    s->corps[0].colonne = col;

    if (tuile > 0) {
        p->grille[lig][col] = 0;
        p->score += tuile;
        ajouterSegmentSerpent(s, ancienneLigne, ancienneColonne, tuile);
        fusionnerSegmentsConsecutifs(p);
    }
    genererTuileApresDeplacement(p);
    if (verifierVictoire(p)) p->etat = ETAT_VICTOIRE;
    else if (aucunDeplacementPossible(p)) p->etat = ETAT_DEFAITE_BLOQUE;
}

/*
Attend une touche et exclut la duree de pause du chronometre
*/
static void mettreEnPausePartie(Partie *p, char *message)
{
    p->secondesCumulees += (int)difftime(time(NULL), p->startTime);
    p->startTime = time(NULL);
    afficherPartie(p, "PAUSE - Appuyez sur une touche pour reprendre.");
    attendreTouche();
    p->startTime = time(NULL);
    strcpy(message, "Partie reprise.");
}

/*
Lit les commandes pendant un intervalle puis garde la direction valide
*/
static void attendreActionsJoueur(Partie *p, char *message)
{
    int ecoule = 0;
    int directionSuivante = p->serpent.direction;
    int commande, direction;

    while (ecoule < DELAI_PAS_MS && p->etat == ETAT_EN_COURS) {
        commande = lireCommandeNonBloquante();
        direction = commandeEnDirection(commande);
        if (direction != -1 && estDirectionValide(&p->serpent, direction)) {
            directionSuivante = direction;
        } else if (commande == CMD_SAUVEGARDER) {
            if (sauvegarderPartie(p) == SAUV_OK) {
                strcpy(message, "Partie sauvegardee dans sauvegarde.txt.");
            } else {
                strcpy(message, "Erreur pendant la sauvegarde.");
            }
        } else if (commande == CMD_PAUSE) {
            mettreEnPausePartie(p, message);
        } else if (commande == CMD_QUITTER) {
            p->etat = ETAT_RETOUR_MENU;
            return;
        }
        attendreMs(TRANCHE_MS);
        ecoule += TRANCHE_MS;
    }
    p->serpent.direction = directionSuivante;
}

/*
Lance la boucle de jeu jusqu'a une victoire, une defaite ou le menu
*/
void jouerPartie(Partie *p)
{
    char message[100] = "Pret ? Appuyez sur une fleche pour commencer.";
    int commande, direction;

    p->etat = ETAT_EN_COURS;
    p->startTime = time(NULL);
    afficherPartie(p, message);
    commande = attendreCommandeDepart();
    p->startTime = time(NULL);
    direction = commandeEnDirection(commande);
    if (direction != -1 && estDirectionValide(&p->serpent, direction)) {
        p->serpent.direction = direction;
    } else if (commande == CMD_QUITTER) {
        p->etat = ETAT_RETOUR_MENU;
    }

    while (p->etat == ETAT_EN_COURS) {
        afficherPartie(p, message);
        message[0] = '\0';
        attendreActionsJoueur(p, message);
        if (p->etat == ETAT_EN_COURS) deplacerSerpentUnPas(p);
    }
    p->secondesCumulees += (int)difftime(time(NULL), p->startTime);
    p->startTime = time(NULL);
    afficherFinPartie(p);
}
=======
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include "jeu.h"
#include "grille.h"
#include "serpent.h"
#include "affichage.h"
#include "sauvegarde.h"

/* Prepare la partie et place le serpent au hasard dans la grille. */
void initialiserNouvellePartie(Partie *p, int taille)
{
    if (taille < TAILLE_MIN || taille > TAILLE_MAX) taille = TAILLE_DEFAUT;

    p->taille = taille;
    p->score = 0;
    p->valeurMax = 2;
    p->etat = ETAT_EN_COURS;
    p->secondesCumulees = 0;
    p->startTime = time(NULL);

    viderGrille(p);
    initialiserSerpent(&p->serpent, taille);
    p->serpent.corps[0].ligne = 1 + rand() % (taille - 2);
    p->serpent.corps[0].colonne = 1 + rand() % (taille - 2);
    p->serpent.direction = rand() % 4;
    genererTuilesInitiales(p);
}

/* Verifie si le serpent a obtenu une valeur de 2048. */
int verifierVictoire(const Partie *p)
{
    int i;

    for (i = 0; i < p->serpent.longueur; i++) {
        if (p->serpent.corps[i].valeur >= OBJECTIF_VICTOIRE) return 1;
    }
    return 0;
}

/* Deplace le serpent et met a jour les tuiles, les fusions et le score. */
void deplacerSerpentUnPas(Partie *p)
{
    Serpent *s = &p->serpent;
    int ligne, colonne, tuile;
    int queueLigne, queueColonne, i;

    calculerProchainePosition(s->corps[0].ligne, s->corps[0].colonne,
                              s->direction, &ligne, &colonne);
    if (estCollisionBord(ligne, colonne, p->taille)) {
        p->etat = ETAT_DEFAITE_BORD;
        return;
    }

    tuile = p->grille[ligne][colonne];
    if (estCollisionCorps(s, ligne, colonne, tuile == 0)) {
        p->etat = ETAT_DEFAITE_CORPS;
        return;
    }

    queueLigne = s->corps[s->longueur - 1].ligne;
    queueColonne = s->corps[s->longueur - 1].colonne;
    for (i = s->longueur - 1; i > 0; i--) {
        s->corps[i].ligne = s->corps[i - 1].ligne;
        s->corps[i].colonne = s->corps[i - 1].colonne;
    }
    s->corps[0].ligne = ligne;
    s->corps[0].colonne = colonne;

    if (tuile > 0) {
        p->grille[ligne][colonne] = 0;
        p->score += tuile;
        ajouterSegmentSerpent(s, queueLigne, queueColonne, tuile);
        p->score += fusionnerSegmentsConsecutifs(s);
        mettreAJourValeurMax(p);
    }

    genererTuileApresDeplacement(p);
    if (verifierVictoire(p)) p->etat = ETAT_VICTOIRE;
    else if (aucunDeplacementPossible(p)) p->etat = ETAT_DEFAITE_BLOQUE;
}

/* Attend un pas de jeu et traite les commandes clavier saisies. */
static void attendreEntreeJoueur(Partie *p)
{
    int i, touche, direction;

    for (i = 0; i < DELAI_PAS_MS / TRANCHE_MS; i++) {
        if (_kbhit()) {
            touche = _getch();
            if (touche == TOUCHE_SPECIALE || touche == 0) {
                touche = _getch();
                direction = -1;
                if (touche == TOUCHE_FLECHE_HAUT) direction = DIR_HAUT;
                if (touche == TOUCHE_FLECHE_BAS) direction = DIR_BAS;
                if (touche == TOUCHE_FLECHE_GAUCHE) direction = DIR_GAUCHE;
                if (touche == TOUCHE_FLECHE_DROITE) direction = DIR_DROITE;
                if (estDirectionValide(&p->serpent, direction)) {
                    p->serpent.direction = direction;
                }
            } else if (touche == 's' || touche == 'S') {
                p->secondesCumulees += (int)difftime(time(NULL), p->startTime);
                p->startTime = time(NULL);
                if (sauvegarderPartie(p) == SAUV_OK) printf("Partie sauvegardee.\n");
                else printf("Erreur de sauvegarde.\n");
            } else if (touche == 'q' || touche == 'Q') {
                p->etat = ETAT_RETOUR_MENU;
                return;
            }
        }
        Sleep(TRANCHE_MS);
    }
}

/* Lance le serpent jusqu'a une victoire, une collision ou le menu. */
void jouerPartie(Partie *p)
{
    p->etat = ETAT_EN_COURS;
    p->startTime = time(NULL);

    while (p->etat == ETAT_EN_COURS) {
        afficherGrille(p->taille, p);
        attendreEntreeJoueur(p);
        if (p->etat == ETAT_EN_COURS) deplacerSerpentUnPas(p);
    }

    p->secondesCumulees += (int)difftime(time(NULL), p->startTime);
    if (p->etat != ETAT_RETOUR_MENU) afficherFinPartie(p);
}
>>>>>>> origin/main
