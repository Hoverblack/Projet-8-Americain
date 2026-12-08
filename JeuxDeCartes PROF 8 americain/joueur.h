#ifndef JOUEUR_H
#define JOUEUR_H
#include "carte.h"

class Joueur
{
    public:
        Joueur();
        void prendreCarte(Carte* c);
        Carte* donnerCarte(unsigned int index = 0);
        unsigned int nombreDeCartes();
        Carte* voirCarte(unsigned int index); // regarde une carte sans la retirer
        void vider();                         // vide la main (nouvelle partie)


    private:
        QVector<Carte*> main;
};

#endif // JOUEUR_H
