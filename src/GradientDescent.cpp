/*
Nicolò Volpato 2145544
Implementazione della classe GradientDescent: algoritmo della discesa del gradiente
a passo costante su una ParsedFunction, calcolo delle derivate parziali e della traiettoria,
e registrazione di tali risultati in un oggetto di tipo DescentResult.
@throw std::invalid_argument se params.N <= 0, se params.a <= 0 oppute NaN oppure se params.soglia < 0 o NaN.
@throw std::runtime_error se il punto iniziale (x0, y0, f(x0, y0)) non è finito
*/

#include "GradientDescent.h"
#include <cmath>
#include <stdexcept>

DescentResult GradientDescent::run(ParsedFunction& function, const Parameters& params) const{
	if (params.N <= 0){
		throw std::invalid_argument("Il numero di iterazioni massime deve essere positivo!");
	}
	if (!std::isfinite(params.a) || params.a <= 0.0){
		throw std::invalid_argument("Il passo deve essere finito e positivo");
	}
	if (!std::isfinite(params.soglia) || params.soglia < 0.0){
		throw std::invalid_argument("La soglia deve essere finita e positiva");
	}
	if (!std::isfinite(params.x0) || !std::isfinite(params.y0)){
		throw std::runtime_error("Coordinate iniziali non finite");
	}
}
