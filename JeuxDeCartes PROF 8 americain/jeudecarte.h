#ifndef JEUDECARTE_H
#define JEUDECARTE_H
//type de carte avec son nom, son image et sa valeur

#include "carte.h"


class JeuDeCarte
{

public:
    JeuDeCarte();
    void battre();
    Carte* donner();
    void rendre(Carte* c);
    void montrer(Carte* c);
    void cacher(Carte* c);
    bool estVide();
    int nombreDeCartes();
    void melanger(); // melange seulement les cartes de "jeu" (pour recycler la defausse)



private:
    //Déclaration des trois tableaux
     Carte sabot[52];//Sabot de cartes.
     QVector<Carte*> jeu, intermediaire; //notre tableau intermédiaire


};

#endif // JEUDECARTE_H
