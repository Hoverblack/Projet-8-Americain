# Projet 8 Américain (Qt / C++) — Structure et plan de travail

> Ce fichier est un **guide**. Il ne modifie aucun fichier existant.
> Le code ci-dessous contient seulement des **déclarations** (squelettes) :
> c'est à vous d'écrire l'intérieur des fonctions, en suivant les indices.

---

## 1. Analyse du projet existant

Le projet actuel est un jeu de **Bataille** à 2 joueurs, fait avec **Qt Widgets**.
Il contient déjà des choses très utiles qu'on va **réutiliser** :

| Fichier | Ce qu'il fait | On le garde ? |
|---|---|---|
| `carte.h/.cpp` | Une carte : nom, couleur (`pique`, `coeur`...), valeur 1→13, image, `QLabel` pour l'afficher, `montrer()` / `cacher()` | ✅ Oui, tel quel |
| `jeudecarte.h/.cpp` | Le paquet de 52 cartes : `battre()`, `donner()`, `rendre()` | ✅ Oui (on ajoutera peut-être `estVide()`) |
| `joueur.h/.cpp` | La main d'un joueur : `prendreCarte()`, `donnerCarte(index)`, `nombreDeCartes()` | ✅ Oui, avec quelques ajouts |
| `mainwindow.*` | Fenêtre + règles de la Bataille (boutons jouer / ramasser) | ❌ À refaire pour le 8 américain |
| `cartes.qrc` + `Jeu_de_cartes/` | Les images (1.png → 52.png, `dos.png`, `tapis.jpg`) | ✅ Oui |

**Rappel des images** (vu dans `jeudecarte.cpp`) :
`1→13` = trèfle, `14→26` = carreau, `27→39` = cœur, `40→52` = pique.
Valeur : `1` = As, `11` = Valet, `12` = Dame, `13` = Roi.

### 👉 Comment procéder sans casser l'original
1. Copiez **tout le dossier** du projet et renommez la copie `HuitAmericain`.
2. Ouvrez la copie dans Qt Creator (`JeuxDeCartes.pro`), supprimez le dossier `build` de la copie.
3. Travaillez **uniquement dans la copie**. L'original reste intact pour comparer.

---

## 2. Les règles (version proposée — à valider ensemble, voir §7)

- 2 joueurs (Humain contre Ordinateur). Chacun reçoit **8 cartes**.
- On retourne une carte du paquet : c'est le début de la **défausse** (le "talon").
- À son tour, un joueur pose une carte **de même couleur OU de même valeur** que la carte du dessus.
- S'il ne peut (ou ne veut) pas jouer : il **pioche 1 carte** et passe son tour.
- Cartes spéciales :
  - **8** : se pose sur n'importe quoi, le joueur **choisit la nouvelle couleur**.
  - **As** : le suivant **pioche 2 cartes** et passe son tour.
  - **Valet** : le suivant **passe son tour**.
  - **2** : (optionnel) le suivant pioche 2.
- Si la pioche est vide : on reprend la défausse (sauf la carte du dessus), on la mélange.
- Le premier qui n'a **plus de cartes** gagne.

---

## 3. Liste des fonctionnalités à développer

1. Distribuer 8 cartes à chaque joueur.
2. Afficher la main du joueur humain (cartes visibles) et celle de l'ordi (dos).
3. Afficher la carte du dessus de la défausse + la pioche.
4. Cliquer sur une de ses cartes pour la jouer.
5. Vérifier si un coup est **valide**.
6. Bouton « Piocher ».
7. Gérer le **tour** (humain → ordi → humain...).
8. Effets spéciaux (8, As, Valet).
9. Choix de couleur après un 8 (petite fenêtre).
10. Intelligence de l'ordinateur (simple : joue la 1re carte valide).
11. Recycler la défausse quand la pioche est vide.
12. Détecter la fin de partie + bouton « Nouvelle partie ».

---

## 4. Organisation en classes

```
HuitAmericain/
├── main.cpp            (inchangé)
├── carte.h / .cpp      (inchangé)
├── jeudecarte.h / .cpp (petits ajouts)
├── joueur.h / .cpp     (petits ajouts)
├── partie.h / .cpp     ★ NOUVEAU : toutes les RÈGLES du jeu (pas d'affichage !)
├── cartecliquable.h/.cpp ★ NOUVEAU : un QLabel qui réagit au clic
└── mainwindow.h / .cpp / .ui  (refait : uniquement l'AFFICHAGE)
```

**Idée clé :** séparer **les règles** (`Partie`) de **l'affichage** (`MainWindow`).
- `Partie` répond à des questions : « ce coup est-il valide ? », « à qui le tour ? », « qui a gagné ? »
- `MainWindow` dessine et transmet les clics à `Partie`.
C'est plus facile à déboguer : si une règle est fausse, on sait que c'est dans `partie.cpp`.

### Schéma
```
MainWindow ──possède──> Partie ──possède──> JeuDeCarte (pioche)
                                  ├────────> Joueur humain
                                  ├────────> Joueur ordi
                                  └────────> QVector<Carte*> defausse
```

---

## 5. Squelettes des fichiers (à compléter par vous)

### 5.1 `jeudecarte.h` — ajouts
```cpp
bool estVide();                       // vrai si plus de cartes dans "jeu"
int  nombreDeCartes();                // taille de "jeu"
```
💡 Indice : `jeu` est un `QVector`. Regardez les fonctions `isEmpty()` et `size()`.

⚠️ Attention : `battre()` remet les **52 cartes** dans le jeu. Pour recycler la défausse,
on n'appelle pas `battre()` : on fera `rendre(c)` pour chaque carte, puis un mélange.
Vous pouvez ajouter une fonction `melanger()` qui mélange seulement `jeu` (même principe que `battre()` sans recopier le sabot).

### 5.2 `joueur.h` — ajouts
```cpp
Carte* voirCarte(unsigned int index); // regarde une carte SANS la retirer
void   vider();                       // vide la main (nouvelle partie)
void   setNom(QString nom);
QString getNom();
bool   estOrdinateur();
void   setOrdinateur(bool ordi);
```
💡 `donnerCarte()` **retire** la carte. Pour l'ordi, on veut d'abord **regarder** les cartes
pour savoir laquelle est jouable → d'où `voirCarte()` (utilisez `main.at(index)`).

### 5.3 `partie.h` ★ (le cœur du projet)
```cpp
#ifndef PARTIE_H
#define PARTIE_H

#include "jeudecarte.h"
#include "joueur.h"

class Partie
{
public:
    Partie();

    // --- Démarrage ---
    void nouvellePartie();             // battre, vider les mains, distribuer 8 cartes, poser 1re carte

    // --- Consultation (pour l'affichage) ---
    Carte*  carteDuDessus();           // dernière carte de la défausse
    Color   couleurDemandee();         // couleur active (change après un 8 !)
    Joueur* joueurCourant();
    Joueur* adversaire();
    Joueur* getHumain();
    Joueur* getOrdi();
    int     nombreCartesPioche();

    // --- Règles ---
    bool coupValide(Carte* c);         // même couleur OU même valeur OU c'est un 8
    bool jouer(unsigned int index);    // le joueur courant pose la carte n°index. Renvoie false si interdit
    void piocher();                    // le joueur courant pioche 1 carte, puis tour suivant
    void choisirCouleur(Color c);      // après un 8
    bool attendChoixCouleur();         // vrai si un 8 vient d'être joué et la couleur n'est pas choisie

    // --- Ordinateur ---
    int  choixOrdi();                  // renvoie l'index de la carte à jouer, ou -1 s'il doit piocher

    // --- Fin ---
    bool    estTerminee();
    Joueur* gagnant();

private:
    void appliquerEffet(Carte* c);     // As, Valet, 8...
    void tourSuivant();                // change de joueur
    Carte* tirerCarte();               // prend une carte de la pioche (recycle la défausse si vide)
    void recyclerDefausse();

    JeuDeCarte pioche;
    QVector<Carte*> defausse;
    Joueur humain, ordi;
    Joueur* courant;                   // pointe sur humain ou ordi
    Color couleurActive;
    bool enAttenteCouleur;
};

#endif
```

### 5.4 `cartecliquable.h` ★
Un `QLabel` ne sait pas dire « on m'a cliqué ». On crée donc une petite classe qui **hérite** de `QLabel`.
```cpp
#include <QLabel>
#include <QMouseEvent>

class CarteCliquable : public QLabel
{
    Q_OBJECT                      // obligatoire pour signals/slots
public:
    CarteCliquable(int index, QWidget* parent = nullptr);
signals:
    void clique(int index);       // envoyé quand on clique
protected:
    void mousePressEvent(QMouseEvent* event) override; // ici : emit clique(index);
private:
    int index;                    // position de la carte dans la main
};
```
💡 Plus simple au début : utiliser un `QPushButton` avec une icône (`setIcon`) au lieu d'un label.
Les deux marchent, choisissez !

### 5.5 `mainwindow.h` (refait)
```cpp
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void carteCliquee(int index);           // le joueur clique sur sa carte
    void on_pushButton_piocher_clicked();
    void on_pushButton_nouvellePartie_clicked();
    void tourOrdi();                        // appelé avec un petit délai (QTimer::singleShot)

private:
    void rafraichir();                      // redessine TOUT à partir de "partie"
    void afficherMainHumain();
    void afficherMainOrdi();                // cartes de dos
    void afficherDefausse();
    Color demanderCouleur();                // QMessageBox / QInputDialog avec 4 choix
    void verifierFin();

    Ui::MainWindow *ui;
    Partie partie;
};
```

### 5.6 Interface `mainwindow.ui` (dans Qt Designer)
- `layoutOrdi` (horizontal) : cartes de l'ordinateur, en haut.
- `labelDefausse` : carte du dessus, au centre. `labelPioche` : image `dos.png` à côté.
- `labelCouleur` : affiche la couleur demandée (utile après un 8).
- `layoutMain` (horizontal) : vos cartes, en bas.
- `pushButton_piocher`, `pushButton_nouvellePartie`, `labelMessage` (« À vous de jouer »...).

---

## 6. Plan de développement étape par étape

Testez **après chaque étape** (compiler + lancer). Ne passez pas à la suivante tant que ça ne marche pas.

| # | Étape | Fichiers | Comment tester |
|---|---|---|---|
| 0 | Copier le projet, vérifier qu'il compile | — | La bataille se lance |
| 1 | Ajouts dans `JeuDeCarte` et `Joueur` | jeudecarte, joueur | `qDebug()` des tailles |
| 2 | Créer `Partie` avec `nouvellePartie()` + accesseurs | partie | `qDebug()` : 8 cartes chacun, 35 dans la pioche, 1 en défausse |
| 3 | Nouvelle interface : afficher main humain + défausse | mainwindow.ui/.cpp | On voit 8 cartes et 1 carte au centre |
| 4 | `coupValide()` | partie | Tester à la main avec `qDebug()` sur quelques cartes |
| 5 | Cliquer une carte → `jouer()` → `rafraichir()` | cartecliquable, mainwindow | La carte part au centre si valide, sinon message |
| 6 | Bouton Piocher + `tourSuivant()` | partie, mainwindow | Le nombre de cartes augmente |
| 7 | Tour de l'ordi (`choixOrdi()` + `QTimer`) | partie, mainwindow | L'ordi joue tout seul |
| 8 | Fin de partie | partie, mainwindow | Message « Gagné / Perdu » |
| 9 | Cartes spéciales : Valet, As, puis 8 + choix couleur | partie, mainwindow | Partie de test |
| 10 | Recyclage de la pioche | partie | Faire beaucoup piocher |
| 11 | Bonus : score, plusieurs ordis, animations | — | — |

**Conseil :** à l'étape 2, vous pouvez déjà jouer une partie entière **en console** (`qDebug`)
avant de faire l'interface. Si les règles marchent en console, l'affichage sera facile.

---

## 7. Explications des notions (niveau débutant)

- **Classe** : un « moule ». `Joueur` décrit ce qu'est un joueur ; `humain` et `ordi` sont deux **objets** fabriqués avec ce moule.
- **`private` / `public`** : `public` = ce que les autres classes ont le droit d'utiliser. `private` = la cuisine interne. Ex : `MainWindow` n'a pas le droit de toucher directement à `defausse`, elle doit appeler `carteDuDessus()`.
- **Pointeur `Carte*`** : une « adresse » vers une carte. Les 52 vraies cartes vivent dans `sabot[52]` (dans `JeuDeCarte`). Les mains, la pioche et la défausse ne contiennent que des **adresses** : une carte n'est jamais copiée, elle **se déplace** d'un tableau à l'autre. ⚠️ Ne faites jamais `delete` sur une `Carte*`.
- **`QVector`** : un tableau qui grandit tout seul. Fonctions utiles : `append()`, `size()`, `at(i)`, `removeAt(i)`, `last()`, `removeLast()`, `isEmpty()`, `clear()`.
- **Signal / slot (Qt)** : un objet **émet** un signal (« on m'a cliqué »), un autre le **reçoit** dans un slot. On les relie avec `connect(emetteur, &Classe::signal, this, &MainWindow::slot);`
- **Héritage** (`class CarteCliquable : public QLabel`) : `CarteCliquable` **est** un `QLabel`, avec en plus notre fonction de clic.
- **`enum Color`** : une liste de noms (`pique`, `coeur`...) plutôt que des nombres → code plus lisible.
- **`QTimer::singleShot(800, this, &MainWindow::tourOrdi);`** : appelle `tourOrdi` dans 0,8 s pour que l'humain voie l'ordi jouer.

### Indices pour les fonctions les plus importantes
- `coupValide(c)` : 3 conditions reliées par `||` (OU). Comparez `c->getColor()` avec `couleurActive` (pas la couleur de la carte du dessus, à cause du 8 !), et `c->getValeur()` avec `carteDuDessus()->getValeur()`.
- `jouer(index)` : (1) regarder la carte avec `voirCarte(index)`, (2) si `!coupValide` → `return false`, (3) sinon `donnerCarte(index)` et `append` dans `defausse`, (4) mettre à jour `couleurActive`, (5) `appliquerEffet`, (6) si ce n'est pas un 8 → `tourSuivant()`.
- `choixOrdi()` : une boucle `for` sur les cartes de l'ordi ; la première pour laquelle `coupValide` est vrai → on renvoie son index. Sinon `return -1`.
- `rafraichir()` : vider les layouts (vous avez déjà `clearLayout()` dans l'ancien code !), puis tout redessiner.
- ⚠️ Piège connu : chaque `Carte` n'a **qu'un seul** `QLabel`. Si une carte passe de la main à la défausse, son label change de parent. Pour la défausse, le plus simple est d'avoir un `labelDefausse` fixe et de faire `labelDefausse->setPixmap(QPixmap(carte->getImage()))`.

---

## 8. Questions à nous poser avant de commencer ✋

1. **Quelles règles exactes** votre prof demande-t-il ? (effets de l'As, du 2, du Valet, du 10 ? Peut-on cumuler les +2 ? Faut-il dire « Carte » quand il reste une carte ?)
2. **Combien de joueurs** ? Humain contre 1 ordi, 2 humains sur le même écran, ou plus ?
3. **Combien de cartes** par joueur au départ (7 ou 8) ?
4. Doit-on **obligatoirement réutiliser** les classes `Carte`, `JeuDeCarte`, `Joueur` du prof ?
5. Le projet doit-il rester en **Qt avec fenêtre**, ou une version console est acceptée ?
6. Date de rendu / combien de personnes dans le groupe (pour se répartir les étapes) ?
