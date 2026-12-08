#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QDebug"
#include <QPushButton>
#include <QMessageBox>
#include <QInputDialog>
#include <QTimer>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->labelMessage->setStyleSheet("color: white;");
    ui->labelTour->setStyleSheet("color: yellow;");
    ui->labelCouleur->setStyleSheet("color: white;");
    ui->labelPiocheNb->setStyleSheet("color: white;");
    ui->labelOrdiNb->setStyleSheet("color: white;");

    ui->labelPioche->setPixmap(QPixmap(":/Jeu_de_cartes/dos.png"));

    partie.nouvellePartie();
    ui->labelMessage->setText("Nouvelle partie !");
    rafraichir();
    finDuCoup();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ---------------- Actions du joueur ----------------

void MainWindow::carteCliquee(int index)
{
    if(partie.joueurCourant() != partie.getHumain()) return;   // pas son tour

    Carte* c = partie.getHumain()->voirCarte(index);
    if(!partie.jouer(index))
    {
        ui->labelMessage->setText("Coup impossible : il faut la meme couleur, la meme valeur ou un 8.");
        return;
    }
    ui->labelMessage->setText("Vous jouez " + texteCarte(c));

    if(partie.attendChoixCouleur())       // on vient de poser un 8
    {
        rafraichir();
        Color choix = demanderCouleur();
        partie.choisirCouleur(choix);
        ui->labelMessage->setText("Vous demandez du " + texteCouleur(choix));
    }
    else if(c->getValeur() == 1 && !partie.estTerminee())
    {
        ui->labelMessage->setText("As ! L'ordinateur pioche 2 cartes et passe son tour. Rejouez.");
    }
    else if(c->getValeur() == 11 && !partie.estTerminee())
    {
        ui->labelMessage->setText("Valet ! L'ordinateur passe son tour. Rejouez.");
    }

    rafraichir();
    finDuCoup();
}

void MainWindow::on_pushButton_piocher_clicked()
{
    if(partie.joueurCourant() != partie.getHumain()) return;

    partie.piocher();
    ui->labelMessage->setText("Vous piochez une carte.");
    rafraichir();
    finDuCoup();
}

void MainWindow::on_pushButton_nouvellePartie_clicked()
{
    partie.nouvellePartie();
    ui->labelMessage->setText("Nouvelle partie !");
    rafraichir();
    finDuCoup();
}

// ---------------- Tour de l'ordinateur ----------------

void MainWindow::tourOrdi()
{
    // securite : si une nouvelle partie a ete lancee entre temps
    if(partie.estTerminee() || partie.joueurCourant() != partie.getOrdi()) return;

    int index = partie.choixOrdi();
    if(index == -1)
    {
        partie.piocher();
        ui->labelMessage->setText("L'ordinateur pioche une carte.");
    }
    else
    {
        Carte* c = partie.getOrdi()->voirCarte(index);
        partie.jouer(index);
        QString texte = "L'ordinateur joue " + texteCarte(c);

        if(partie.attendChoixCouleur())
        {
            Color choix = partie.couleurOrdi();
            partie.choisirCouleur(choix);
            texte += " et demande du " + texteCouleur(choix);
        }
        else if(c->getValeur() == 1 && !partie.estTerminee())
        {
            texte += " : vous piochez 2 cartes et passez votre tour.";
        }
        else if(c->getValeur() == 11 && !partie.estTerminee())
        {
            texte += " : vous passez votre tour.";
        }
        ui->labelMessage->setText(texte);
    }

    rafraichir();
    finDuCoup();
}

// Apres chaque coup : fin de partie ? tour de qui ?
void MainWindow::finDuCoup()
{
    if(verifierFin()) return;

    if(partie.joueurCourant() == partie.getOrdi())
    {
        ui->labelTour->setText("L'ordinateur reflechit...");
        ui->pushButton_piocher->setEnabled(false);
        QTimer::singleShot(1000, this, &MainWindow::tourOrdi);   // l'ordi joue dans 1 seconde
    }
    else
    {
        ui->labelTour->setText("A vous de jouer !");
        ui->pushButton_piocher->setEnabled(true);
    }
}

bool MainWindow::verifierFin()
{
    if(!partie.estTerminee()) return false;

    ui->pushButton_piocher->setEnabled(false);
    if(partie.gagnant() == partie.getHumain())
    {
        ui->labelTour->setText("Bravo, vous avez gagne !");
        QMessageBox::information(this, "Fin de partie", "Bravo, vous avez gagne !");
    }
    else
    {
        ui->labelTour->setText("L'ordinateur a gagne...");
        QMessageBox::information(this, "Fin de partie", "Perdu, l'ordinateur a gagne.");
    }
    return true;
}

// ---------------- Affichage ----------------

void MainWindow::rafraichir()
{
    afficherMainHumain();
    afficherMainOrdi();
    afficherDefausse();
    ui->labelPiocheNb->setText("Pioche : " + QString::number(partie.nombreCartesPioche()));
    ui->labelCouleur->setText("Couleur demandee : " + texteCouleur(partie.couleurDemandee()));
}

void MainWindow::afficherMainHumain()
{
    clearLayout(ui->layoutMain);
    Joueur* humain = partie.getHumain();
    bool sonTour = (partie.joueurCourant() == humain) && !partie.estTerminee();

    for(unsigned int i=0;i<humain->nombreDeCartes();i++)
    {
        Carte* c = humain->voirCarte(i);
        QPushButton* bouton = new QPushButton();
        bouton->setIcon(QIcon(c->getImage()));
        bouton->setIconSize(QSize(65,95));
        bouton->setFixedSize(69,99);
        bouton->setEnabled(sonTour);
        // quand on clique sur ce bouton, on appelle carteCliquee(i)
        int index = i;
        connect(bouton, &QPushButton::clicked, this, [=]() { carteCliquee(index); });
        ui->layoutMain->addWidget(bouton);
    }
}

void MainWindow::afficherMainOrdi()
{
    clearLayout(ui->layoutOrdi);
    Joueur* ordi = partie.getOrdi();

    for(unsigned int i=0;i<ordi->nombreDeCartes();i++)
    {
        QLabel* dos = new QLabel();
        dos->setPixmap(QPixmap(":/Jeu_de_cartes/dos.png"));
        dos->setScaledContents(true);
        dos->setFixedSize(50,72);
        ui->layoutOrdi->addWidget(dos);
    }
    ui->labelOrdiNb->setText("Ordinateur : " + QString::number(ordi->nombreDeCartes()) + " cartes");
}

void MainWindow::afficherDefausse()
{
    ui->labelDefausse->setPixmap(QPixmap(partie.carteDuDessus()->getImage()));
}

Color MainWindow::demanderCouleur()
{
    QStringList choix;
    choix << "Pique" << "Coeur" << "Carreau" << "Trefle";
    QString reponse = QInputDialog::getItem(this, "Vous avez joue un 8", "Choisissez la couleur :", choix, 0, false);

    if(reponse == "Coeur") return coeur;
    if(reponse == "Carreau") return carreau;
    if(reponse == "Trefle") return trefle;
    return pique;   // Pique, ou si on ferme la fenetre
}

void MainWindow::clearLayout(QLayout* layout)
{
    while(layout->count() >0)
    {
        QLayoutItem *item = layout->takeAt(0);
        QWidget *widget = item->widget();
        widget->hide();
        widget->deleteLater();   // detruit le widget un peu plus tard (sans risque)
        delete item;
    }
}

QString MainWindow::texteCouleur(Color c)
{
    switch(c)
    {
        case pique: return "Pique";
        case coeur: return "Coeur";
        case carreau: return "Carreau";
        case trefle: return "Trefle";
    }
    return "";
}

QString MainWindow::texteCarte(Carte* c)
{
    QString valeur;
    switch(c->getValeur())
    {
        case 1: valeur = "As"; break;
        case 11: valeur = "Valet"; break;
        case 12: valeur = "Dame"; break;
        case 13: valeur = "Roi"; break;
        default: valeur = QString::number(c->getValeur());
    }
    return valeur + " de " + texteCouleur(c->getColor());
}
