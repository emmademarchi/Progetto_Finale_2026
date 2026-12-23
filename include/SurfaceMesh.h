/*
Emma De Marchi 2137423
questa classe campiona la griglia e crea triangoli validi
*/
#ifndef SURFACEMESH_H
#define SURFACEMESH_H
#include "Types.h" //serve per il dominio
#include <vector> //per vertici e triangoli
#include <cstddef> //per size_t
//#include <cmath> per std::isfinite va nel cpp

struct Vertex
{
    double x, y, z; //coordinate di un punto nella griglia
    bool valid;
};

struct Triangle
{
    std::size_t a, b, c; //sono le posizioni dei 3 vertici di un triangolo
};

class ParsedFunction;

class SurfaceMesh
{
    public:
        SurfaceMesh(ParsedFunction& func, const Domain& d, std::size_t nx, std::size_t ny); 
        //da sapere se il metodo f di nicolò è const o no per capire se mettere const func, controllare che domain si chiami così su types.h

        //metodi di lettura 
        const std::vector<Vertex>& getVertices() const ;
        const std::vector<Triangle>& getTriangles() const ;
        std::size_t getNX() const ;
        std::size_t getNY() const ;
        double getZMax() const ;
        double getZMin() const ;
    private:
    std::vector<Vertex> vertices_;
    std::vector<Triangle> triangles_;
    std::size_t nx_, ny_;
    double zMax_, zMin_;
};

#endif
