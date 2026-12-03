#include <stdio.h>
#include <time.h>
#include "sauvegarde.h"

/*
verifie que v est une puissance de 2 (2, 4, 8...) jusqu'a 2048
*/
int sauvValeurValide(int v)
{
    int puissance = 2;

    if (v < 2 || v > OBJECTIF_VICTOIRE) {
        return 0;
    }
    while (puissance < v) {
        puissance = puissance * 2;
    }
    return puissance == v;
}

/*
verifie que taille, direction, etat, longueur, score et temps sont dans des bornes correctes
*/
int sauvVerifierSimples(const Partie *p)
{
    if (p->taille < TAILLE_MIN || p->taille > TAILLE_MAX) {
        return 0;
    }
    if (p->serpent.direction < DIR_HAUT || p->serpent.direction > DIR_DROITE) {
        return 0;
    }
    if (p->etat < ETAT_EN_COURS || p->etat > ETAT_RETOUR_MENU) {
        return 0;
    }
    if (p->serpent.longueur < 1 || p->serpent.longueur > p->taille * p->taille) {
        return 0;
    }
    if (p->score < 0 || p->secondesCumulees < 0 || p->valeurMax < 0) {
        return 0;
    }
    return 1;
}

/*
pour chaque segment ça va verifié qu'il est dans la grille, que sa
valeur est correcte et inferieure a valeurMax, qu'il n'est pas
sur une tuile ni sur un autre segment
*/
int sauvVerifierSerpent(const Partie *p)
{
    int i;
    int j;
    int lig;
    int col;

    for (i = 0; i < p->serpent.longueur; i++) {
        lig = p->serpent.corps[i].ligne;
        col = p->serpent.corps[i].colonne;
        if (lig < 0 || lig >= p->taille || col < 0 || col >= p->taille) {
            return 0;
        }
        if (!sauvValeurValide(p->serpent.corps[i].valeur)) {
            return 0;
        }
        if (p->serpent.corps[i].valeur > p->valeurMax) {
            return 0;
        }
        if (p->grille[lig][col] != 0) {
            return 0;
        }
        for (j = 0; j < i; j++) {
            if (p->serpent.corps[j].ligne == lig &&
                p->serpent.corps[j].colonne == col) {
                return 0;
            }
        }
    }
    return 1;
}

/*
Fonction    : sauvVerifierGrille
Auteur      : Yassine
Param       : p - partie a verifier
Traitement  : verifie que chaque case de la grille vaut 0 ou une valeur valide
Retour      : 1 si la grille est correcte, 0 sinon
*/
int sauvVerifierGrille(const Partie *p)
{
    int lig;
    int col;

    for (lig = 0; lig < p->taille; lig++) {
        for (col = 0; col < p->taille; col++) {
            if (p->grille[lig][col] != 0 &&
                !sauvValeurValide(p->grille[lig][col])) {
                return 0;
            }
        }
    }
    return 1;
}

/*
lance les trois verifications (simples, grille, serpent)
*/
int sauvVerifierPartie(const Partie *p)
{
    if (!sauvVerifierSimples(p)) {
        return 0;
    }
    if (!sauvVerifierGrille(p)) {
        return 0;
    }
    return sauvVerifierSerpent(p);
}

/*
lit la taille, les valeurs simples, les segments puis la grille
en verifiant a chaque fois que fscanf a lu tous les nombres
*/
int sauvLireFichier(FILE *f, Partie *c)
{
    int i;
    int lig;
    int col;

    for (lig = 0; lig < TAILLE_MAX; lig++) {
        for (col = 0; col < TAILLE_MAX; col++) {
            c->grille[lig][col] = 0;
        }
    }
    if (fscanf(f, "%d", &c->taille) != 1) {
        return 0;
    }
    if (fscanf(f, "%d %d %d %d %d %d", &c->score, &c->valeurMax, &c->etat,
               &c->secondesCumulees, &c->serpent.direction,
               &c->serpent.longueur) != 6) {
        return 0;
    }
    if (c->taille < TAILLE_MIN || c->taille > TAILLE_MAX) {
        return 0;
    }
    if (c->serpent.longueur < 1 || c->serpent.longueur > MAX_SEGMENTS) {
        return 0;
    }
    for (i = 0; i < c->serpent.longueur; i++) {
        if (fscanf(f, "%d %d %d", &c->serpent.corps[i].ligne,
                   &c->serpent.corps[i].colonne,
                   &c->serpent.corps[i].valeur) != 3) {
            return 0;
        }
    }
    for (lig = 0; lig < c->taille; lig++) {
        for (col = 0; col < c->taille; col++) {
            if (fscanf(f, "%d", &c->grille[lig][col]) != 1) {
                return 0;
            }
        }
    }
    return 1;
}

/*
verifie la partie, puis ecrit dans le fichier la taille, les
valeurs simples, les segments du serpent et la grille
*/
int sauvegarderPartie(const Partie *p)
{
    FILE *f;
    int i;
    int lig;
    int col;

    if (!sauvVerifierPartie(p)) {
        return SAUV_ERREUR;
    }
    f = fopen(FICHIER_SAUVEGARDE, "w");
    if (f == NULL) {
        return SAUV_ERREUR;
    }
    fprintf(f, "%d\n", p->taille);
    fprintf(f, "%d %d %d %d %d %d\n", p->score, p->valeurMax, p->etat,
            p->secondesCumulees, p->serpent.direction, p->serpent.longueur);
    for (i = 0; i < p->serpent.longueur; i++) {
        fprintf(f, "%d %d %d\n", p->serpent.corps[i].ligne,
                p->serpent.corps[i].colonne, p->serpent.corps[i].valeur);
    }
    for (lig = 0; lig < p->taille; lig++) {
        for (col = 0; col < p->taille; col++) {
            fprintf(f, "%d ", p->grille[lig][col]);
        }
        fprintf(f, "\n");
    }
    if (fclose(f) != 0) {
        return SAUV_ERREUR;
    }
    return SAUV_OK;
}

/*
lit le fichier dans une copie, verifie la copie, puis la recopie
dans p et remet startTime a l'heure actuelle
*/
int chargerPartie(Partie *p)
{
    Partie copie;
    FILE *f;
    int lecture;

    f = fopen(FICHIER_SAUVEGARDE, "r");
    if (f == NULL) {
        return SAUV_ABSENT;
    }
    lecture = sauvLireFichier(f, &copie);
    fclose(f);
    if (lecture == 0) {
        return SAUV_INVALIDE;
    }
    if (!sauvVerifierPartie(&copie)) {
        return SAUV_INVALIDE;
    }
    copie.startTime = time(NULL);
    *p = copie;
    return SAUV_OK;
}

/*
essaie d'ouvrir le fichier de sauvegarde en lecture
*/
int fichierSauvegardeExiste(void)
{
    FILE *f;

    f = fopen(FICHIER_SAUVEGARDE, "r");
    if (f == NULL) {
        return 0;
    }
    fclose(f);
    return 1;
}
