/*
Nicolò Volpato 2145544
Implementazione di ParsedFunction: variabili x e y,
compilazione della funzione e derivate
*/
#include "ParsedFunction.h"
#include <stdexcept>

ParsedFunction::ParsedFunction(const std::string exprStr): exprString(exprStr){
	symbolTable.add_variable("x", xVar);
	symbolTable.add_variable("y", yVar);
	symbolTable.add_constants();

	expression.register_symbol_table(symolTable);

	exprtk::parser<double> parser;
	if (!parser.compile(exprString, expression))
}
