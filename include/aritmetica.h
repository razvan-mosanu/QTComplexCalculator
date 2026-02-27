#ifndef ARITMETICA_H
#define ARITMETICA_H

#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QString>
#include "rpn.h"

class Aritmetica : public QWidget
{
    Q_OBJECT
private:
    QLineEdit *editInput;
    QLabel *rezultat;
    struct DateInput{QString a;};
    DateInput iaDatele();
    RPN *parser;

public:
    explicit Aritmetica(QWidget *parent = nullptr);
public slots:
    void Afis();
};

#endif // ARITMETICA_H
