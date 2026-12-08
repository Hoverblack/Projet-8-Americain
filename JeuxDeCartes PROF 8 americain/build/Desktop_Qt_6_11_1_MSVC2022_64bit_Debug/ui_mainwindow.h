/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QLabel *label;
    QLabel *labelOrdiNb;
    QWidget *widgetOrdi;
    QHBoxLayout *layoutOrdi;
    QLabel *labelPioche;
    QLabel *labelPiocheNb;
    QLabel *labelDefausse;
    QLabel *labelCouleur;
    QLabel *labelTour;
    QLabel *labelMessage;
    QWidget *widgetMain;
    QHBoxLayout *layoutMain;
    QPushButton *pushButton_piocher;
    QPushButton *pushButton_nouvellePartie;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1278, 821);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(-10, -20, 1290, 820));
        label->setPixmap(QPixmap(QString::fromUtf8(":/Jeu_de_cartes/tapis.jpg")));
        label->setScaledContents(true);
        labelOrdiNb = new QLabel(centralwidget);
        labelOrdiNb->setObjectName("labelOrdiNb");
        labelOrdiNb->setGeometry(QRect(20, 10, 400, 25));
        QFont font;
        font.setPointSize(14);
        labelOrdiNb->setFont(font);
        widgetOrdi = new QWidget(centralwidget);
        widgetOrdi->setObjectName("widgetOrdi");
        widgetOrdi->setGeometry(QRect(20, 40, 1240, 80));
        layoutOrdi = new QHBoxLayout(widgetOrdi);
        layoutOrdi->setSpacing(2);
        layoutOrdi->setObjectName("layoutOrdi");
        layoutOrdi->setSizeConstraint(QLayout::SizeConstraint::SetFixedSize);
        layoutOrdi->setContentsMargins(0, 0, 0, 0);
        labelPioche = new QLabel(centralwidget);
        labelPioche->setObjectName("labelPioche");
        labelPioche->setGeometry(QRect(430, 230, 100, 145));
        labelPioche->setScaledContents(true);
        labelPiocheNb = new QLabel(centralwidget);
        labelPiocheNb->setObjectName("labelPiocheNb");
        labelPiocheNb->setGeometry(QRect(430, 380, 150, 25));
        QFont font1;
        font1.setPointSize(12);
        labelPiocheNb->setFont(font1);
        labelDefausse = new QLabel(centralwidget);
        labelDefausse->setObjectName("labelDefausse");
        labelDefausse->setGeometry(QRect(580, 230, 100, 145));
        labelDefausse->setScaledContents(true);
        labelCouleur = new QLabel(centralwidget);
        labelCouleur->setObjectName("labelCouleur");
        labelCouleur->setGeometry(QRect(720, 290, 400, 30));
        labelCouleur->setFont(font);
        labelTour = new QLabel(centralwidget);
        labelTour->setObjectName("labelTour");
        labelTour->setGeometry(QRect(20, 450, 700, 35));
        QFont font2;
        font2.setPointSize(16);
        font2.setBold(true);
        labelTour->setFont(font2);
        labelMessage = new QLabel(centralwidget);
        labelMessage->setObjectName("labelMessage");
        labelMessage->setGeometry(QRect(20, 490, 1240, 30));
        labelMessage->setFont(font1);
        widgetMain = new QWidget(centralwidget);
        widgetMain->setObjectName("widgetMain");
        widgetMain->setGeometry(QRect(20, 540, 1240, 110));
        layoutMain = new QHBoxLayout(widgetMain);
        layoutMain->setSpacing(2);
        layoutMain->setObjectName("layoutMain");
        layoutMain->setSizeConstraint(QLayout::SizeConstraint::SetFixedSize);
        layoutMain->setContentsMargins(0, 0, 0, 0);
        pushButton_piocher = new QPushButton(centralwidget);
        pushButton_piocher->setObjectName("pushButton_piocher");
        pushButton_piocher->setGeometry(QRect(430, 680, 140, 35));
        pushButton_nouvellePartie = new QPushButton(centralwidget);
        pushButton_nouvellePartie->setObjectName("pushButton_nouvellePartie");
        pushButton_nouvellePartie->setGeometry(QRect(600, 680, 160, 35));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1278, 22));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "8 americain", nullptr));
        label->setText(QString());
        labelOrdiNb->setText(QCoreApplication::translate("MainWindow", "Ordinateur :", nullptr));
        labelPioche->setText(QString());
        labelPiocheNb->setText(QCoreApplication::translate("MainWindow", "Pioche :", nullptr));
        labelDefausse->setText(QString());
        labelCouleur->setText(QCoreApplication::translate("MainWindow", "Couleur demandee :", nullptr));
        labelTour->setText(QString());
        labelMessage->setText(QString());
        pushButton_piocher->setText(QCoreApplication::translate("MainWindow", "Piocher", nullptr));
        pushButton_nouvellePartie->setText(QCoreApplication::translate("MainWindow", "Nouvelle partie", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
