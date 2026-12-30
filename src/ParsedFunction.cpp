/*
Nicolò Volpato 2145544
Implementazione di ParsedFunction: variabili x e y,
compilazione della funzione e derivate
*/
#include "ParsedFunction.h"
#include <stdexcept>
// Costruttore che registra le variabili in symbolTable ed eventuali costanti utili alla compilazione della funzione
// Parser compila la stringa. Può lanciare eccezioni std::runtime_error
ParsedFunction::ParsedFunction(const std::string exprStr): exprString(exprStr){
	symbolTable.add_variable("x", xVar);
	symbolTable.add_variable("y", yVar);
	symbolTable.add_constants();

	expression.register_symbol_table(symbolTable);
	
	exprtk::parser<double> parser;
	if (!parser.compile(exprString, expression))
		throw std::runtime_error("Errore nella compilazione della funzione" + exprString);
}

