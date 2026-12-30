/*
Nicolò Volpato 2145544
ParsedFunction prende la stringa della funzione f(x, y),
la compila con ExprTk, la valuta e calcola le sue derivate.
Vengono disattivati la copia e l'assegnamento: pericolo di dangling pointer. 
*/
#ifndef PARSEDFUNCTION_H
#define PARSEDFUNCTION_H

#include <string>
#include "exprtk.hpp"

class ParsedFunction{
public:
	// costruttore e distruttore:
    explicit ParsedFunction(const std::string& exprString);
    ~ParsedFunction() = default;
	// copia e assegnamento disattivati:
	ParsedFunction(const ParsedFunction&) = delete;
	ParsedFunction operator=(const ParsedFunction&) = delete;
	// calcolo del valore della funzione nel punto (x, y)
	double f(double x, double y);
	// calcolo delle derivate parziali in x e in y
	double partialDerivateX(double x, double y, double h = 1e-5);
	double partialDerivateY(double x, double y, double h = 1e-5);
	// restituisce la funzione come stringa, inserita come input
	const std::string& toString() const;

private:
	// Dati membro
    std::string exprString;
    double xVar = 0.0;
    double yVar = 0.0;
    exprtk::symbol_table<double> symbolTable;
    exprtk::expression<double> expression;
};
#endif
