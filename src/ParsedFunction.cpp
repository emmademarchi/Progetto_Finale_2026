/*
Nicolò Volpato 2145544
Implementazione di ParsedFunction: variabili x e y,
compilazione della funzione e derivate
*/
#include "ParsedFunction.h"
#include <stdexcept>
// Costruttore che registra le variabili in symbolTable ed eventuali costanti utili alla compilazione della funzione
// Parser compila la stringa. Può lanciare eccezioni std::runtime_error
ParsedFunction::ParsedFunction(const std::string& exprStr): exprString(exprStr){
	symbolTable.add_variable("x", xVar);
	symbolTable.add_variable("y", yVar);
	symbolTable.add_constants();

	expression.register_symbol_table(symbolTable);
	
	exprtk::parser<double> parser;
	if (!parser.compile(exprString, expression))
		throw std::runtime_error("Errore nella compilazione della funzione: " + exprString);
}

// calcola e ritorna il valore della funzione nel punto (x, y)
double ParsedFunction::f(double x, double y){
	xVar = x;
	yVar = y;
	return expression.value();
}
// calcolo delle derivate parziali in x e in y
double ParsedFunction::partialDX(double x, double y, double h){
	return (f(x+h,y)-f(x-h,y))/(2.0*h);
}
double ParsedFunction::partialDY(double x, double y, double h){
	return (f(x,y+h)-f(x,y-h))/(2.0*h);
}
// restituisce la stringa della funzione inserita in input
const std::string& ParsedFunction::toString() const{
	return exprString;
}
