#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLayout>
#include "partie.h"


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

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
    void tourOrdi();                        // appele avec un petit delai (QTimer::singleShot)

private:
    void rafraichir();                      // redessine TOUT a partir de "partie"
    void afficherMainHumain();
    void afficherMainOrdi();                // cartes de dos
    void afficherDefausse();
    Color demanderCouleur();                // fenetre avec 4 choix
    bool verifierFin();                     // vrai si la partie est finie
    void finDuCoup();                       // regarde a qui le tour apres chaque coup
    void clearLayout(QLayout* layout);
    QString texteCouleur(Color c);
    QString texteCarte(Carte* c);

    Ui::MainWindow *ui;
    Partie partie;
};
#endif // MAINWINDOW_H
