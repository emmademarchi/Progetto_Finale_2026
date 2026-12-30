/*
Nicolò Volpato 2145544
ParsedFunction prende la stringa della funzione f(x, y),
la compila con ExptrTk, la valuta e calcola le sue derivate.
Vengono disttivati la copia e l'assegnamento: pericolo di dangling pointer. 
*/
#ifndef PARSEDFUNCTION_H
#define PARSEDFUNCTION_H

#include <string>
#include "exprtk.hpp"

class ParsedFunction{
public:
  
// Dati membro
private:
  std::string exprString;
  double xVar_ = 0.0;
  double yVar_ = 0.0;
  exprtk::symbol_table<double> symbolTable;
  exprtk::expression<double> expression;
};
#endif
