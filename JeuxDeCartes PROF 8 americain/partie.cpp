#include "partie.h"

Partie::Partie()
{
    courant = &humain;
    couleurActive = pique;
    enAttenteCouleur = false;
}

void Partie::nouvellePartie()
{
    pioche.battre();          // remet les 52 cartes et les melange
    humain.vider();
    ordi.vider();
    defausse.clear();

    // 8 cartes chacun, une par une
    for(int i=0;i<8;i++)
    {
        humain.prendreCarte(pioche.donner());
        ordi.prendreCarte(pioche.donner());
    }

    // premiere carte de la defausse (pas d'effet special au depart)
    defausse.append(pioche.donner());
    couleurActive = carteDuDessus()->getColor();

    courant = &humain;        // l'humain commence
    enAttenteCouleur = false;
}

// ----- Consultation -----

Carte* Partie::carteDuDessus()
{
    return defausse.last();
}

Color Partie::couleurDemandee()
{
    return couleurActive;
}

Joueur* Partie::joueurCourant()
{
    return courant;
}

Joueur* Partie::adversaire()
{
    if(courant == &humain) return &ordi;
    else return &humain;
}

Joueur* Partie::getHumain()
{
    return &humain;
}

Joueur* Partie::getOrdi()
{
    return &ordi;
}

int Partie::nombreCartesPioche()
{
    return pioche.nombreDeCartes();
}

// ----- Regles -----

bool Partie::coupValide(Carte* c)
{
    if(c == nullptr) return false;
    if(c->getValeur() == 8) return true;                              // le 8 se pose sur tout
    if(c->getColor() == couleurActive) return true;                   // meme couleur
    if(c->getValeur() == carteDuDessus()->getValeur()) return true;   // meme valeur
    return false;
}

bool Partie::jouer(unsigned int index)
{
    if(estTerminee() || enAttenteCouleur) return false;

    Carte* c = courant->voirCarte(index);
    if(!coupValide(c)) return false;     // coup interdit : on ne touche a rien

    courant->donnerCarte(index);         // la carte quitte la main...
    defausse.append(c);                  // ...et va sur la defausse
    couleurActive = c->getColor();

    // le joueur n'a plus de cartes : il a gagne, on s'arrete la
    if(courant->nombreDeCartes() == 0) return true;

    if(c->getValeur() == 8)
    {
        enAttenteCouleur = true;         // on attend choisirCouleur()
    }
    else
    {
        appliquerEffet(c);
    }
    return true;
}

void Partie::appliquerEffet(Carte* c)
{
    if(c->getValeur() == 1)              // As : l'adversaire pioche 2 cartes et passe son tour
    {
        for(int i=0;i<2;i++)
        {
            Carte* p = tirerCarte();
            if(p != nullptr) adversaire()->prendreCarte(p);
        }
        // pas de tourSuivant() : le meme joueur rejoue
    }
    else if(c->getValeur() == 11)        // Valet : l'adversaire passe son tour
    {
        // pas de tourSuivant() : le meme joueur rejoue
    }
    else                                 // carte normale
    {
        tourSuivant();
    }
}

void Partie::choisirCouleur(Color c)
{
    couleurActive = c;
    enAttenteCouleur = false;
    tourSuivant();
}

bool Partie::attendChoixCouleur()
{
    return enAttenteCouleur;
}

void Partie::piocher()
{
    if(estTerminee() || enAttenteCouleur) return;

    Carte* c = tirerCarte();
    if(c != nullptr) courant->prendreCarte(c);   // si tout est vide, on passe juste son tour
    tourSuivant();
}

void Partie::tourSuivant()
{
    courant = adversaire();
}

Carte* Partie::tirerCarte()
{
    if(pioche.estVide()) recyclerDefausse();
    return pioche.donner();              // renvoie nullptr s'il n'y a vraiment plus rien
}

void Partie::recyclerDefausse()
{
    // on garde la carte du dessus, toutes les autres retournent dans la pioche
    Carte* dessus = defausse.last();
    defausse.removeLast();

    for(int i=0;i<defausse.size();i++)
    {
        pioche.rendre(defausse.at(i));
    }
    defausse.clear();
    defausse.append(dessus);

    pioche.melanger();
}

// ----- Ordinateur -----

int Partie::choixOrdi()
{
    // la premiere carte valide de sa main
    for(unsigned int i=0;i<ordi.nombreDeCartes();i++)
    {
        if(coupValide(ordi.voirCarte(i))) return i;
    }
    return -1;   // aucune carte : il doit piocher
}

Color Partie::couleurOrdi()
{
    // l'ordi demande la couleur de sa premiere carte
    if(ordi.nombreDeCartes() > 0) return ordi.voirCarte(0)->getColor();
    return pique;
}

// ----- Fin -----

bool Partie::estTerminee()
{
    return humain.nombreDeCartes() == 0 || ordi.nombreDeCartes() == 0;
}

Joueur* Partie::gagnant()
{
    if(humain.nombreDeCartes() == 0) return &humain;
    if(ordi.nombreDeCartes() == 0) return &ordi;
    return nullptr;
}
