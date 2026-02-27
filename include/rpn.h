#ifndef RPN_H
#define RPN_H

#include <stack>
#include <string>
#include <QString>

class RPN
{
private:
    std::stack<double> stiva_numere;
    std::stack<char> stiva_operatori;
    QString statusEroare;
    int getPrecedenta(char op);
    bool esteAsociativDreapta(char op);
    void executaOperatieDePeStiva();

public:
    RPN();
    void adaugaSimbol(const char &n);
    void adaugaNumar(const double &n);
    void reset();
    double getRezultatFinal();
    bool executaOperatie(const std::string& op);
    bool areEroare() const { return !statusEroare.isEmpty(); }
    QString getMesajEroare() const { return statusEroare; }
    void setEroare(const QString& msg) { statusEroare = msg; }
};

#endif // RPN_H
