#include"horlogedigitale.h"
#include<QString>
#include<QDebug>

HorlogeDigitale::HorlogeDigitale(QWidget *parent) : QLCDNumber(parent)
{
    //initialiselavaleurducompteurdeticd’horloge
    m_valeur = 0;
    //instancieletimer(basedetemps)del’horloge
    m_timer =new QTimer( this);
    //connectelesignald’expiration(timeout)d’unepériode(topd’horloge)auslottic()
    connect(m_timer, SIGNAL(timeout()), this, SLOT(tic()));
    //personnalisel’afficheur
    setStyleSheet("background-color:black;color:green;");
    setDigitCount(12);
    setSegmentStyle(QLCDNumber::Filled);
    setFixedSize(this->width()*8, this->height()*3); //agranditsataille
}
HorlogeDigitale::~HorlogeDigitale()
{
    qDebug() << "~HorlogeDigitale()";
}
long HorlogeDigitale::getMinute(){
    return (m_valeur%36000)/600;
}
long HorlogeDigitale::getHeure(){
    return m_valeur/36000;
}
long HorlogeDigitale::getSeconde(){
    return (m_valeur%36000%600)/10;
}
long HorlogeDigitale::getDizieme(){
    return (m_valeur%10);
}
void HorlogeDigitale::fixer(int h, int m, int s){
    m_valeur = h*36000 + m*600 + s*10;
}
void HorlogeDigitale::update(){
    QString heure, minute, seconde, dizieme;
    //met àjourl’affichagedel’horloge
    if (getHeure() < 10)
        heure = "0" + QString::number(getHeure());
    else heure = QString::number(getHeure());

    if (getMinute() < 10)
        minute = "0" + QString::number(getMinute());
    else minute = QString::number(getMinute());

    if (getSeconde() < 10)
        seconde = "0" + QString::number(getSeconde());
    else seconde = QString::number(getSeconde());

    dizieme = QString::number(getDizieme());

    QString text = heure + ":" + minute + ":" + seconde + ":" + dizieme;
    display(text);
}

void HorlogeDigitale::tic(){
    m_valeur++;
    update();
}
void HorlogeDigitale::demarrer(int top/*=PERIODE*/){
    qDebug() << "HorlogeDigitale::demarrer()";
    m_timer->start(top);
}
void HorlogeDigitale::arreter()
{
    m_timer->stop();
    qDebug() << "HorlogeDigitale::arreter()";
}
