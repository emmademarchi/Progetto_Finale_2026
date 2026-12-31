/*
Nicolò Volpato 2145544
Implementazione della classe GradientDescent: algoritmo della discesa del gradiente
a passo costante su una ParsedFunction, calcolo delle derivate parziali e della traiettoria,
e registrazione di tali risultati in un oggetto di tipo DescentResult.
@throw std::invalid_argument se params.N <= 0, se params.a <= 0 oppure NaN oppure se params.soglia < 0 o NaN.
@throw std::runtime_error se il punto iniziale (x0, y0, f(x0, y0)) non è finito
*/

#include "GradientDescent.h"
#include <cmath>
#include <stdexcept>
#include <string>

DescentResult GradientDescent::run(ParsedFunction& function, const Parameters& params) const{
	// Controllo dello stato di inizio
	if (params.N <= 0){
		throw std::invalid_argument("Il numero di iterazioni massime deve essere positivo!");
	}
	if (!std::isfinite(params.a) || params.a <= 0.0){
		throw std::invalid_argument("Il passo deve essere finito e positivo");
	}
	if (!std::isfinite(params.soglia) || params.soglia < 0.0){
		throw std::invalid_argument("La soglia deve essere finita e non negativa");
	}
	if (!std::isfinite(params.x0) || !std::isfinite(params.y0)){
		throw std::runtime_error("Coordinate iniziali non finite");
	}

	double x = params.x0;
	double y = params.y0;
	double z = function.f(x, y);
	if (!std::isfinite(z)){
		throw std::runtime_error("Il valore della funzione nel punto (" + std::to_string(x) + "," + std::to_string(y) + ") non è finito.");
	}
	// Inizializzazione del risultato e registrazione del punto di inizio
	DescentResult result;
	result.iterations = 0;
	result.converged = false;
	result.reachedN = false;
	result.leftDomain = false;
	result.path.push_back({x, y, z});
	// Registra eventuali uscite dal dominio (senza interrompere l'algoritmo)
	if (x < params.D.xMin || x > params.D.xMax || y < params.D.yMin || y > params.D.yMax){
		result.leftDomain = true;
	}
	// Calcolo del gradiente e verifica della convergenza
	for (int k = 0; k < params.N; ++k){
		const double gx = function.partialDX(x, y);
		const double gy = function.partialDY(x, y);
		const double norma = std::sqrt(gx*gx + gy*gy);
		// Interruzione del ciclo al verificarsi di una norma non numerica
		if(!std::isfinite(norma)){
			break;
		}
		if (norma < params.soglia){
			result.converged = true;
			break;
		}
		// Calcolo del punto successivo e valore di f corrispondente
		const double nextX = x - params.a * gx;
		const double nextY = y - params.a * gy;
		if (!std::isfinite(nextX) || !std::isfinite(nextY)){
			break;
		}

		const double nextZ = function.f(nextX, nextY);
		if (!std::isfinite(nextZ)){
			break;
		}

		x = nextX;
		y = nextY;
		z = nextZ;
		// Aggiunta netta traiettoria "path" del punto candidato, aggiornamento dell'iterazione corrente
		result.path.push_back({x, y, z});
		++result.iterations;
		if (x < params.D.xMin || x > params.D.xMax || y < params.D.yMin || y > params.D.yMax){
			result.leftDomain = true;
		}
	}
	// Segnala il raggiungimenti del numero di iterazioni massime,
	// solo se non si è prima verificata la convergenza
	if (!result.converged && result.iterations >= params.N){
		result.reachedN = true;
	}
	return result;
}
