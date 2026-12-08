#include "joueur.h"

Joueur::Joueur()
{

}

void Joueur::prendreCarte(Carte* c)
{
    main.append(c);
}

Carte* Joueur::donnerCarte(unsigned int index)
{
    if(index<main.size())
    {
        Carte* c = main.at(index);
        main.removeAt(index);
        return c;
    }
    else return nullptr;
}

unsigned Joueur::nombreDeCartes()
{
    return main.size();
}

Carte* Joueur::voirCarte(unsigned int index)
{
    if(index<main.size()) return main.at(index);
    else return nullptr;
}

void Joueur::vider()
{
    main.clear();
}
