/*
Nicolò Volpato 2145544
Implementazione della classe GradientDescent: algoritmo della discesa del gradiente
a passo costante su una ParsedFunction, calcolo delle derivate parziali e della traiettoria,
e registrazione di tali risultati in un oggetto di tipo DescentResult.
@throw std::invalid_argument se params.N < 0, se params.a <= 0 oppute NaN oppure se params.soglia < 0 o NaN.
@throw std::runtime_error se il punto iniziale (x0, y0, f(x0, y0)) non è finito
*/

#include "GradientDescent.h"
#include <cmath>
#include <stdexcept>

DescentResult GradientDescent::run(ParsedFunction& function, const Parameters& params) const{
	
}
