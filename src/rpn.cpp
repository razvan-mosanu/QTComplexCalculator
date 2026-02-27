#include "rpn.h"
#include "AlgoritmiMatematici.h"

RPN::RPN() { statusEroare = ""; }

void RPN::adaugaSimbol(const char &c)
{
    if (c == '(') stiva_operatori.push(c);
    else if (c == ')')
    {
        while (!stiva_operatori.empty() && stiva_operatori.top() != '(')
            executaOperatieDePeStiva();
        if (!stiva_operatori.empty()) stiva_operatori.pop();
    }
    else
    {
        while (!stiva_operatori.empty() && stiva_operatori.top() != '(')
        {
            char opTop = stiva_operatori.top();
            int pC = getPrecedenta(c);
            int pTop = getPrecedenta(opTop);
            if (pTop > pC || (pTop == pC && !esteAsociativDreapta(c))) executaOperatieDePeStiva();
            else break;
        }
        stiva_operatori.push(c);
    }
}

void RPN::adaugaNumar(const double &n)
{
    stiva_numere.push(n);
}

int RPN::getPrecedenta(char op)
{
    if(op == 'v' || op == '^') return 4;
    if (op == '*' || op == '/') return 3;
    if (op == '+' || op == '-') return 2;
    return 0;
}

bool RPN::esteAsociativDreapta(char op)
{
    return (op == '^' || op == 'v');
}

void RPN::executaOperatieDePeStiva()
{
    if (stiva_operatori.empty() || areEroare()) return;
    char op = stiva_operatori.top();
    stiva_operatori.pop();
    std::string s(1, op);
    executaOperatie(s);
}

double RPN::getRezultatFinal()
{
    while (!stiva_operatori.empty())
        executaOperatieDePeStiva();
    if (areEroare()) return 0;
    if (stiva_numere.size() != 1)
    {
        setEroare("Eroare: Format invalid!");
        return 0;
    }
    return stiva_numere.top();
}

void RPN::reset()
{
    while(!stiva_operatori.empty())
        stiva_operatori.pop();
    while(!stiva_numere.empty())
        stiva_numere.pop();
    statusEroare = "";
}

bool RPN::executaOperatie(const std::string& op)
{
    if (stiva_numere.size() < 2)
    {
        setEroare("Eroare: Prea puțini operanzi!");
        return false;
    }
    double b = stiva_numere.top();
    stiva_numere.pop();
    double a = stiva_numere.top();
    stiva_numere.pop();
    if (op == "+") stiva_numere.push(a + b);
    else if (op == "-") stiva_numere.push(a - b);
    else if (op == "*") stiva_numere.push(a * b);
    else if (op == "/")
    {
        if (b == 0)
        {
            setEroare("Eroare: Împărțire la zero!");
            return false;
        }
        stiva_numere.push(a / b);
    }
    else if (op == "^")
    {
        if(b < 0) stiva_numere.push(1.0 / AlgoritmiMatematici::Ridicare_la_Putere(a, -int(b)));
        else stiva_numere.push(AlgoritmiMatematici::Ridicare_la_Putere(a, int(b)));
    }
    else if (op == "v")
    {
        if(b < 0)
        {
            setEroare("Eroare: Radical de ordin negativ!");
            return false;
        }
        if (a < 0 && (int)b % 2 == 0)
        {
            setEroare("Eroare: Radical par din negativ!");
            return false;
        }
        stiva_numere.push(AlgoritmiMatematici::Radical(a, b));
    }
    return true;
}
