/*
Nicolò Volpato 2145544
Dichiarazione della classe GradientDescent su una ParsedFunction
L'algoritmo restituisce DescentResult che contiene la traiettoria (path)
e i flag di terminazione (converged, reachedN, leftDomain)
*/
#ifndef GRADIENTDESCENT_H
#define GRADIENTDESCENT_H

#include "ParsedFunction.h"
#include "Types.h"

class GradientDescent{
public:
	/*
	Esegue l'algoritmo della discesa del gradiente a passo costante a partire da params
	@param function = funzione compilata tramite ExprTk
	@param params = punto iniziale, passo, iterazioni massime, soglia del gradiente e dominio
	@return Restituisce un oggetto di tipo DescentResult
	*/
	DescentResult run(ParsedFunction& function, const Parameters& params) const;
};

#endif
