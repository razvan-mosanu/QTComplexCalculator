#include "aritmetica.h"
#include "rpn.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFormLayout>
#include <cmath>
#include <QString>

Aritmetica::Aritmetica(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout_principal = new QVBoxLayout(this);
    editInput = new QLineEdit(this);
    rezultat = new QLabel("Rezultat : 0", this);
    layout_principal->addWidget(editInput);
    layout_principal->addWidget(rezultat);
    QPushButton *calculeaza = new QPushButton("Calculeaza", this);
    layout_principal->addWidget(calculeaza);
    layout_principal->addStretch();

    connect(calculeaza, &QPushButton::clicked, this, &Aritmetica::Afis);
    parser = new RPN();
}


Aritmetica::DateInput Aritmetica::iaDatele()
{
    QString a = editInput->text();
    return {a};
}

void Aritmetica::Afis()
{
    DateInput d = iaDatele();
    int i, n;
    QString x;
    bool poateFiSemn = true;
    n = d.a.size();
    parser->reset();
    for(i = 0; i < n; i++)
    {
        if(d.a[i].isSpace()) continue;
        if(d.a[i] != 'v' && d.a[i].isLetter())
        {
            rezultat->setText("AI ADAUGAT LITERE!");
            return;
        }
        if(d.a[i].isDigit() || (d.a[i] == '-' && poateFiSemn))
        {
            x = "";
            if(d.a[i] == '-')
            {
                x.push_back('-');
                i++;
                while(i < n && d.a[i].isSpace()) i++;
            }
            while(i < n && d.a[i].isDigit())
            {
                x.push_back(d.a[i]);
                i++;
            }
            if(i < n - 1 && (d.a[i] == '.' || d.a[i] == ',') && d.a[i+1].isDigit())
            {
                x.push_back('.');
                i++;
                while(i < n && d.a[i].isDigit())
                {
                    x.push_back(d.a[i]);
                    i++;
                }
            }
            else if(i < n - 1 && (d.a[i] == '.' || d.a[i] == ',') && d.a[i+1].isDigit() == false)
            {
                rezultat->setText("NU ESTE CORECT SCRIS!");
                return;
            }
            i--;
            parser->adaugaNumar(x.toDouble());
            poateFiSemn = false;
        }
        else if(d.a[i] == '(')
        {
            parser->adaugaSimbol('(');
            poateFiSemn = true;
        }
        else if(d.a[i] == ')')
        {
            parser->adaugaSimbol(')');
            poateFiSemn = false;
        }
        else
        {
            parser->adaugaSimbol(d.a[i].toLatin1());
            poateFiSemn = true;
        }
        if (parser->areEroare()) break;
    }
    double rez = parser->getRezultatFinal();
    if (parser->areEroare()) rezultat->setText(parser->getMesajEroare());
    else rezultat->setText("Rezultat: " + QString::number(rez));
}
