/*
Nicolò Volpato 2145544
Header dei tipi condivisi tra parsing, discesa del gradiente, mesh, viewer e main.
*/

#ifndef TYPES_H
#define TYPES_H

#include <vector>

// Dominio rettangolare della funzione inserito come input: [xMin, xMax]x[yMin, yMax].
struct Domain{
  double xMin;
  double xMax;
  double yMin;
  double yMax;
};
// Punto in 3 dimensioni: (x, y, z=f(x, y)).
struct Point{
  double x;
  double y;
  double z;
};
/*
Parametri utili alla discesa del gradiente:
  @param x0, y0 = punto iniziale
  @param a = passo costante
  @param N = numero massimo di iterazioni
  @param soglia = soglia sulla norma del gradiente
  @param D = Dominio della funzione
*/
struct Parameters{
  double x0, y0;
  double a;
  int N;
  double soglia;
  Domain D;
};
/*
Esito dell'algoritmo: 
  @param path = traiettoria
  @param converged = true se la norma del gradiente è scesa sotto la soglia
  @param reachedN = true se si è raggiunto N, numero di iterazioni massime senza convergenza
  @param leftDomain = true se almeno un punto della traiettoria è uscito dal dominio D
  @param iterations = conteggio iterazioni
*/
struct DescentResult{
  std::vector<Point> path;
  bool converged = false;
  bool reachedN = false;
  bool leftDomain = false;
  int iterations = 0;
};

#endif
