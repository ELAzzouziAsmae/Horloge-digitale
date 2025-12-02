#ifndef IHMHORLOGE_H
#define IHMHORLOGE_H

#include <QtCore>
#include <qglobal.h>
#include <QtGui>
#include <QtWidgets>

class HorlogeDigitale;
class IHMHorloge : public QWidget
{
    Q_OBJECT

private:

    QPushButton *boutonReglage;
    HorlogeDigitale *horloge;
    QTimeEdit *editionHeure;
    QLabel *footer;
    QLabel *titre;

public:
    IHMHorloge(QWidget *parent = 0);
    ~IHMHorloge();

private slots:
    void regler();
    void quitter();

signals:
    void depart(int);
    void arret();
};
#endif
