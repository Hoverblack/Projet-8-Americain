#ifndef PARTIE_H
#define PARTIE_H

#include "jeudecarte.h"
#include "joueur.h"

// Toutes les regles du 8 americain (pas d'affichage ici)
class Partie
{
public:
    Partie();

    // --- Demarrage ---
    void nouvellePartie();             // battre, vider les mains, distribuer 8 cartes, poser 1re carte

    // --- Consultation (pour l'affichage) ---
    Carte*  carteDuDessus();           // derniere carte de la defausse
    Color   couleurDemandee();         // couleur active (change apres un 8 !)
    Joueur* joueurCourant();
    Joueur* adversaire();
    Joueur* getHumain();
    Joueur* getOrdi();
    int     nombreCartesPioche();

    // --- Regles ---
    bool coupValide(Carte* c);         // meme couleur OU meme valeur OU c'est un 8
    bool jouer(unsigned int index);    // le joueur courant pose la carte n°index. Renvoie false si interdit
    void piocher();                    // le joueur courant pioche 1 carte, puis tour suivant
    void choisirCouleur(Color c);      // apres un 8
    bool attendChoixCouleur();         // vrai si un 8 vient d'etre joue et la couleur n'est pas choisie

    // --- Ordinateur ---
    int   choixOrdi();                 // index de la carte a jouer, ou -1 s'il doit piocher
    Color couleurOrdi();               // couleur choisie par l'ordi apres un 8

    // --- Fin ---
    bool    estTerminee();
    Joueur* gagnant();

private:
    void appliquerEffet(Carte* c);     // As, Valet, ou rien
    void tourSuivant();                // change de joueur
    Carte* tirerCarte();               // prend une carte de la pioche (recycle la defausse si vide)
    void recyclerDefausse();

    JeuDeCarte pioche;
    QVector<Carte*> defausse;
    Joueur humain, ordi;
    Joueur* courant;                   // pointe sur humain ou ordi
    Color couleurActive;
    bool enAttenteCouleur;
};

#endif // PARTIE_H
