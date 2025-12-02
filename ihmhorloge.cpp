
#include "ihmhorloge.h"
#include "horlogedigitale.h"
#include<QDebug>
#include<QString>

IHMHorloge::IHMHorloge(QWidget *parent) : QWidget(parent)
{
    //Leswidgets
    footer = new QLabel("CLICK <b>CTRL+Q</b> TO QUIT ");
    footer -> setStyleSheet("font-size:1;color:red");
    QLabel *titreLabel = new QLabel(" <b><i> HORLOGE DIGITALE </i></b>", this);
    titreLabel -> setStyleSheet("text-decoration: underline;color:'#483D8B';font-size:2");
    titreLabel->setFont(QFont("Arial", 18, QFont::Bold));
    titreLabel->setAlignment(Qt::AlignCenter);
    titre=new QLabel("DEVLOPED BY <b> BOUARBI TAOUFIQ & EL AZZOUZI ASMAE & HAMDOUNE KHALIL");
    titre -> setStyleSheet("color:'#778899';font-size:3");
    titre->setAlignment(Qt::AlignCenter);
    horloge = new HorlogeDigitale(this);
    editionHeure = new QTimeEdit(QTime::currentTime(), this);
    editionHeure->setDisplayFormat("HH:mm:ss");
    editionHeure->setStyleSheet("color:black;background:gray;font-size:2;text-align: center");

    boutonReglage = new QPushButton("Régler");
    boutonReglage->setDefault(true);
    boutonReglage->setStyleSheet("color:black;background:gray;font-size:1");
    horloge->setStyleSheet("color:'#B0C4DE';background:white;font-size:2");

    QAction *actionQuitter = new QAction("&Quitter", this);
    actionQuitter->setShortcut(QKeySequence(QKeySequence::Quit));
    addAction(actionQuitter);

    QVBoxLayout *layoutPrincipal = new QVBoxLayout;

    layoutPrincipal->addWidget(titreLabel);
    layoutPrincipal->addWidget(horloge);
    layoutPrincipal->addWidget(editionHeure);
    layoutPrincipal->addWidget(boutonReglage);
    layoutPrincipal->addWidget(footer);
    layoutPrincipal->addWidget(titre);

    setLayout(layoutPrincipal);

    connect(this, SIGNAL(depart(int)), horloge, SLOT(demarrer(int)));
    connect(this, SIGNAL(arret()), horloge, SLOT(arreter()));
    connect(boutonReglage, SIGNAL(clicked()), this, SLOT(regler()));
    connect(actionQuitter, SIGNAL(triggered()), this, SLOT(quitter()));
    //La fenêtre
    setWindowTitle("Horloge digitale");
    setFixedHeight(sizeHint().height());
    setFixedWidth(sizeHint().width());
    //resteenavantplansanslabarredetitre(déplaceravecAlt+clicgauche)
    setWindowFlags(Qt::WindowStaysOnTopHint | Qt::FramelessWindowHint);
    //lemenucontextuel
    setContextMenuPolicy(Qt::ActionsContextMenu);

    //Initialisation
    horloge->fixer(editionHeure->time().hour(), editionHeure->time().minute(), editionHeure->time().second());
    emit depart(PERIODE); //démarragedel’horloge
}

IHMHorloge::~IHMHorloge()
{
    //arrêtdel’horloge
    emit arret();
    qDebug() << "~IHMHorloge()";
}

void IHMHorloge::regler()
{
    //arrêtdel’horloge
    emit arret();
    //paramétragedel’horloge
    int minutes = editionHeure->time().minute();
    int heures = editionHeure->time().hour();
    int secondes = editionHeure->time().second();
    horloge->fixer(heures, minutes, secondes);
    //redémarragedel’horloge
    emit depart(PERIODE);
}
void IHMHorloge::quitter()
{
    //onfermelafenêtre
    close();
}
