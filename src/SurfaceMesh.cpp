/*
Emma De Marchi 2137423
implementazione dell'header SurfaceMesh.h
*/

#include "SurfaceMesh.h"
#include "ParsedFunction.h"
#include <cmath>
#include <limits> //per zMax e zMin
#include <stdexcept>

/*
costruttore: campiona la funzione su una griglia regolare di nx*ny punti nel rettangolo del dominio
costruisce i vertici (x, y, f(x,y)) e ne controlla la validità. poi percorre tutte le celle della griglia e per 
ognuna aggiunge i due triangoli A-B-C e B-D-C solo se i loro vertici sono tutti validi. calcola anche il
minimo e il massimo di z tra i vertici validi
@param func funzione passata per riferimento
@param d dominio della funzione
@param nx numero di campioni per asse x
@param ny numero di campioni per asse y
@throw eccezione se nx e ny sono minori di 2
*/
SurfaceMesh::SurfaceMesh(ParsedFunction& func, const Domain& d, std::size_t nx, std::size_t ny)
    :nx_(nx), ny_(ny), zMax_(std::numeric_limits<double>::lowest()), zMin_(std::numeric_limits<double>::max())
{
    //la griglia non può essere minore di 2 x 2
    if(nx < 2 || ny < 2)
    {
        throw std::invalid_argument("la griglia non può essere minore di 2 x 2");
    }
    //preparo il vettore dei vertici con nx x ny elementi
    vertices_.resize(nx * ny);
    //calcolo dei passi di campionamento
    double passoX = (d.xMax - d.xMin) / static_cast<double>(nx_ - 1);
    double passoY = (d.yMax - d.yMin) / static_cast<double>(ny_ - 1);

    for(std::size_t i = 0; i < ny; ++i)
    {
        for(std::size_t j = 0; j < nx; ++j)
        {
            double x = d.xMin + static_cast<double>(j) * passoX;
            double y = d.yMin + static_cast<double>(i) * passoY;
            double z = func.f(x, y); //da chiedere a nicolo come si chiama la funzione che valuta f(x,y)

            bool valid = std::isfinite(z);

            vertices_[i * nx_ + j] = {x, y, z, valid};

            if(valid)
            {
                if(z < zMin_)
                {
                    zMin_ = z;
                }
                if(z > zMax_)
                {
                    zMax_ = z;
                } 
            }
        }
    }

    //se nessun vertice è valido cambio i valori di zMin e zMax in 0.0
    if(zMin_ > zMax_)
    {
        zMin_ = 0.0;
        zMax_ = 0.0;
    }


    for(std::size_t i = 0; i < ny_ -1; ++i)
    {
        for(std::size_t j = 0; j < nx_ -1; ++j)
        {
            std::size_t A = i * nx_ + j;
            std::size_t B = A + 1;
            std::size_t C = A + nx_;
            std::size_t D = C + 1;

            //controllo di validità triangolo ABC
            if(vertices_[A].valid && vertices_[B].valid && vertices_[C].valid)
            {
                triangles_.push_back({A, B, C});
            }
            //controllo di validità triangolo BDC
            if(vertices_[B].valid && vertices_[D].valid && vertices_[C].valid)
            {
                triangles_.push_back({B, D, C});
            }
        }
    }
}

/*
restituisce il vettore con tutti i vertici della griglia(compresi quelli non validi) in ordine per riga
indice = riga * nx + colonna
*/
const std::vector<Vertex>& SurfaceMesh::getVertices() const
{
    return vertices_;
}

/*
restituisce il vettore dei triangoli validi
*/
const std::vector<Triangle>& SurfaceMesh::getTriangles() const
{
    return triangles_;
}

/*
restituiscono il numero di campioni usati lungo x e lungo y. servono a chi legge i vertici per ricostruirne la
struttura per righe e colonne
*/
std::size_t SurfaceMesh::getNX() const
{
    return nx_;
}

std::size_t SurfaceMesh::getNY() const
{
    return ny_;
}

/*
restituiscono il valore minimo e massimo di z tra i soli vertici validi
*/
double SurfaceMesh::getZMax() const
{
    return zMax_;
}

double SurfaceMesh::getZMin() const
{
    return zMin_;
}
